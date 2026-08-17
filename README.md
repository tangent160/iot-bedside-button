# iot-bedside-button

A bedside button that toggles a TP-Link Kasa HS200 light switch over the local network. Built on an M5Stack Atom Lite (ESP32) with PlatformIO + Arduino.

## Hardware

- [M5Stack Atom Lite](https://docs.m5stack.com/en/core/ATOM%20Lite) — button on GPIO39
- TP-Link Kasa HS200 smart switch (hardware v2.0, legacy TP-Link Smart Home protocol on port 9999)

## Setup

1. Install [PlatformIO](https://platformio.org/) (`pipx install platformio`).
2. Copy `.env.example` to `.env` and set your WiFi credentials:
   ```
   WIFI_SSID=your-ssid
   WIFI_PASSWORD=your-password
   ```
   Credentials are compiled into the firmware at build time; `.env` is gitignored.
3. Build and flash (device appears as `/dev/ttyUSB0`):
   ```
   pio run -t upload && pio device monitor
   ```

## How it works

- On first boot the device connects to WiFi, broadcasts a discovery request for up to 30 seconds, and pairs with the first HS200 it finds. The pairing (IP + device ID) is saved to flash so it survives power cycles.
- On later boots it contacts the saved switch directly, checking that the device ID still matches — if the address was reassigned to a different device, or the switch is unreachable, it rediscovers rather than toggling the wrong light.
- Recovery is automatic. While unpaired it retries discovery every 60 seconds (once WiFi is up), and a failed toggle retries, then rediscovers. A power cut that reboots both devices sorts itself out within about a minute.
- The device stays fully awake and connected at all times, so a button press sends the toggle immediately. It reboots itself every 24 hours.

## Usage

- **Short press** — toggle the light.
- **Hold 5 seconds** — clear the saved switch and pair again (rediscovery).

Status and errors are reported on the serial console (`pio device monitor`, 115200 baud).
