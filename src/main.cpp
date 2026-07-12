#include <M5Unified.h>
#include <Preferences.h>
#include <WiFi.h>

#include "kasa.h"

// Atom Lite hardware: button on GPIO39 (M5.BtnA), RGB LED on GPIO27 (kept off)
static constexpr int LED_PIN = 27;
static constexpr uint32_t LONG_PRESS_MS = 5000;
static constexpr uint32_t DISCOVERY_TIMEOUT_MS = 30000;
static constexpr uint32_t WIFI_TIMEOUT_MS = 30000;
static constexpr uint32_t IDLE_TIMEOUT_MS = 5UL * 60 * 1000;
static constexpr uint32_t REBOOT_INTERVAL_MS = 24UL * 60 * 60 * 1000;

static Preferences prefs;
static IPAddress kasaIp;
static bool paired = false;
static int relayState = -1;

static bool lowPower = false;
static uint32_t lastActivityMs = 0;
static bool longPressHandled = false;

// Blocks until connected; retries after each timeout.
static void connectWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  while (true) {
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    Serial.printf("Connecting to WiFi '%s'", WIFI_SSID);
    uint32_t start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < WIFI_TIMEOUT_MS) {
      delay(250);
      Serial.print(".");
    }
    if (WiFi.status() == WL_CONNECTED) break;
    Serial.println("\nWiFi connect failed, retrying");
    WiFi.disconnect();
    delay(1000);
  }
  Serial.printf("\nConnected, IP: %s\n", WiFi.localIP().toString().c_str());
}

static void savePairing(const KasaDevice &dev) {
  prefs.putString("ip", dev.ip.toString());
  prefs.putString("deviceId", dev.deviceId);
  Serial.printf("Saved Kasa device %s (%s) to NVS\n",
                dev.ip.toString().c_str(), dev.deviceId.c_str());
}

// Discover an HS200 on the LAN, save it, and update state.
static bool pairDevice() {
  KasaDevice dev;
  if (!kasaDiscover(dev, DISCOVERY_TIMEOUT_MS)) {
    paired = false;
    return false;
  }
  kasaIp = dev.ip;
  relayState = dev.relayState;
  paired = true;
  savePairing(dev);
  return true;
}

// Boot: use saved device if it responds; otherwise (re)discover.
static void initKasa() {
  String savedIp = prefs.getString("ip", "");
  if (!savedIp.isEmpty() && kasaIp.fromString(savedIp)) {
    Serial.printf("Trying saved Kasa device at %s\n", savedIp.c_str());
    int state = kasaGetStatus(kasaIp);
    if (state >= 0) {
      relayState = state;
      paired = true;
      Serial.printf("Saved device OK, relay=%d\n", state);
      return;
    }
    Serial.println("Saved device unreachable, rediscovering");
  }
  pairDevice();
}

static void enterLowPower() {
  Serial.println("Entering low power mode");
  lowPower = true;
  setCpuFrequencyMhz(80);
  WiFi.setSleep(WIFI_PS_MAX_MODEM);
}

static void exitLowPower() {
  lowPower = false;
  setCpuFrequencyMhz(240);
  WiFi.setSleep(false);
  Serial.println("Exiting low power mode");
}

static void handleToggle() {
  if (!paired) {
    Serial.println("Not paired; hold button 5s to pair");
    return;
  }
  int result = kasaToggle(kasaIp);
  if (result < 0) {
    Serial.println("Toggle failed");
    relayState = -1;
  } else {
    Serial.printf("Toggled, relay=%d\n", result);
    relayState = result;
  }
}

static void handlePairingReset() {
  Serial.println("Long press: clearing saved Kasa device");
  prefs.clear();
  paired = false;
  relayState = -1;
  pairDevice();
}

void setup() {
  // Force the RGB LED off: it can power up lit with random data otherwise.
  // Done before M5.begin() (its autodetect probes GPIO27) and repeated after,
  // with a short delay so the LED is powered up before the first write.
  delay(100);
  neopixelWrite(LED_PIN, 0, 0, 0);

  auto cfg = M5.config();
  M5.begin(cfg);
  Serial.begin(115200);
  neopixelWrite(LED_PIN, 0, 0, 0);  // again, in case M5 autodetect disturbed it

  prefs.begin("kasa", false);
  connectWifi();
  initKasa();
  lastActivityMs = millis();
}

void loop() {
  M5.update();

  if (WiFi.status() != WL_CONNECTED) {
    if (lowPower) exitLowPower();
    Serial.println("WiFi lost, reconnecting...");
    connectWifi();
  }

  bool activity = false;

  if (M5.BtnA.pressedFor(LONG_PRESS_MS) && !longPressHandled) {
    longPressHandled = true;
    activity = true;
    if (lowPower) exitLowPower();
    handlePairingReset();
  }

  if (M5.BtnA.wasReleased()) {
    if (longPressHandled) {
      longPressHandled = false;  // don't also toggle after a long hold
    } else {
      activity = true;
      if (lowPower) exitLowPower();
      handleToggle();
    }
  }

  if (activity) {
    lastActivityMs = millis();
  } else if (!lowPower && millis() - lastActivityMs > IDLE_TIMEOUT_MS) {
    enterLowPower();
  }

  // Daily reboot for long-term robustness; button handlers above have
  // completed, so no Kasa command is in flight here.
  if (millis() > REBOOT_INTERVAL_MS) {
    Serial.println("24h uptime reached, rebooting");
    ESP.restart();
  }

  delay(10);
}
