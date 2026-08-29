# iot-bedside-button

This is a bedside button that toggles a TP-Link Kasa HS200 light switch on the local network. The button is an M5Stack Atom Lite (ESP32). The firmware uses PlatformIO and the Arduino framework.

## Hardware

The project needs these parts:

- [M5Stack Atom Lite](https://docs.m5stack.com/en/core/ATOM%20Lite), with the button on GPIO39.
- TP-Link Kasa HS200 smart switch, hardware v2.0. This switch speaks the legacy TP-Link Smart Home protocol on port 9999.

## Setup

1. Install [PlatformIO](https://platformio.org/) with `pipx install platformio`.
2. Copy `.env.example` to `.env`.
3. Put your WiFi credentials into `.env`:
   ```
   WIFI_SSID=your-ssid
   WIFI_PASSWORD=your-password
   ```
   The build puts these credentials into the firmware. The file `.env` is in `.gitignore`.
4. Build the firmware and write it to the device:
   ```
   pio run -t upload && pio device monitor
   ```
   The device shows as `/dev/ttyUSB0`.

## How it works

On the first boot the device connects to WiFi. Then it broadcasts a discovery request for a maximum of 30 seconds. It pairs with the first HS200 that answers. The device saves the pairing, that is the IP address and the device ID, to flash. Thus the pairing stays after a power cycle.

On a later boot the device speaks to the saved switch directly. It also makes sure that the device ID agrees. If the address now belongs to a different device, or if the switch does not answer, the device discovers again. As a result, it does not toggle the wrong light.

The recovery is automatic. While the device is unpaired, it discovers again every 60 seconds, but only when WiFi is up. If a toggle fails, the device tries again, then discovers again. If a power cut reboots both devices, they pair again in approximately one minute.

The device stays awake and connected at all times. Thus a button press sends the toggle immediately. The device reboots itself every 24 hours.

## Usage

The button has two functions:

- Short press: Toggle the light.
- Hold for 5 seconds: Erase the saved switch and pair again.

The device gives status and errors on the serial console. To read them, operate `pio device monitor` at 115200 baud.

## Limits

The firmware speaks only the legacy TP-Link Smart Home protocol. Newer Kasa hardware uses the KLAP protocol. This firmware does not speak KLAP. Discovery accepts only a model with a name that starts with `HS200`.

## Documents

The repository holds these documents:

- [CHANGELOG.md](CHANGELOG.md): The notable changes of each release.
- [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md): The licenses of the components that this project uses.
- [CLAUDE.md](CLAUDE.md): Guidance for work with Claude Code.

## License

This project is under the MIT license. For the full text, read [LICENSE.md](LICENSE.md).
