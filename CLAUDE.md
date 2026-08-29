# CLAUDE.md

This file gives guidance to Claude Code (claude.ai/code) for work in this repository.

## Project

This repository holds the firmware for a bedside button. The button is an M5Stack Atom Lite (ESP32-PICO-D4). The button toggles a TP-Link Kasa HS200 (hardware v2.0) light switch on the LAN. The firmware uses PlatformIO and the Arduino framework.

## Commands

Use these commands:

- `pio run` builds the firmware. The build needs `.env` in the root of the repository. If `.env` is not there, the build stops with a clear message.
- `pio run -t upload` writes the firmware to the device. The device shows as `/dev/ttyUSB0`.
- `pio device monitor` opens the serial monitor at 115200 baud.

## Configuration

The WiFi credentials come from `.env`. This file is in `.gitignore`. For an example, read `.env.example`. The PlatformIO pre-script `load_env.py` puts `WIFI_SSID` and `WIFI_PASSWORD` into the build as compile-time defines. There is no runtime configuration.

## Architecture

`src/kasa.{h,cpp}` is the client for the legacy Kasa protocol. This client uses the XOR "autokey" cipher with key 171. Discovery is a UDP broadcast on port 9999 with no length prefix. Commands go over TCP on port 9999 with a 4-byte big-endian length prefix. Discovery accepts only models with a name that starts with `HS200`. Newer Kasa hardware uses the KLAP protocol. This client does not speak KLAP.

`src/main.cpp` holds the boot flow, the button handling, and a 24-hour `ESP.restart()`. The boot flow connects to WiFi. Then it reads the saved device from NVS with `Preferences` in the namespace `kasa`. If there is no saved device, the firmware discovers for 30 seconds and saves the result. A short press of the button toggles the light. A hold of 5 seconds erases the NVS data and discovers again. The hold is latched, thus the release does not also toggle the light.

The pairing recovers by itself. `trySavedDevice()` accepts the address only when the saved `deviceId` agrees with the answer from that address. As a result, a new DHCP address cannot make the button toggle a different device. `handleToggle()` first tries again, then discovers again, then tries again. After that it clears `paired`. While the device is unpaired, `loop()` discovers again every 60 seconds with a short 5-second window. The 30-second window is only for the boot flow and for manual pairing. Discovery comes after the blocking WiFi-reconnect step, thus it never operates without a network.

The firmware has no sleep mode and no low-power mode. This is deliberate. Modem sleep is off (`WiFi.setSleep(false)`) and the CPU stays at 240MHz. The earlier low-power mode did not work well enough, thus it was removed. The firmware reports status only in the serial log. The firmware also has no LED code. This too is deliberate. The LED code caused reliability problems, thus it was removed. For more information, read the memory files.

## Documentation

Keep these files current with each change:

- `CHANGELOG.md`: Add each notable change under `Unreleased`. The user makes the releases and starts the version bumps. Do not make a release yourself.
- `THIRD-PARTY-NOTICES.md`: Update this file when you add or remove a library in `platformio.ini`.
- `README.md`: This file is for a human on the repository page.
- `LICENSE.md`: The project is under the MIT license.

## Hardware facts

The hardware has these properties:

- Board: `m5stack-atom` (ESP32-PICO-D4, 4MB flash).
- Button: GPIO39, through `M5.BtnA` of M5Unified.
- RGB LED: GPIO27. The firmware does not use this LED.

CAUTION: If you add LED support again, initialize FastLED at the top of `setup()`, before `M5.begin()`. The hardware autodetect of M5Unified examines GPIO27. If FastLED starts later, the autodetect stops all LED writes during setup on a cold boot.
