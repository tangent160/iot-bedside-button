# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project

Firmware for an M5Stack Atom Lite (ESP32-PICO-D4) bedside button that toggles a TP-Link Kasa HS200 (hw v2.0) light switch over the LAN. PlatformIO + Arduino framework.

## Commands

- `pio run` — build (requires `.env` in repo root; fails with a clear message otherwise)
- `pio run -t upload` — flash the device (shows up as `/dev/ttyUSB0`)
- `pio device monitor` — serial monitor at 115200 baud

## Configuration

WiFi credentials come from `.env` (gitignored; see `.env.example`). `load_env.py` is a PlatformIO pre-script that injects `WIFI_SSID` / `WIFI_PASSWORD` as compile-time defines — there is no runtime config.

## Architecture

- `src/kasa.{h,cpp}` — Kasa legacy protocol client: XOR "autokey" cipher (key 171), UDP broadcast discovery on port 9999 (no length prefix), TCP commands on port 9999 (4-byte big-endian length prefix). Discovery filters to models starting with `HS200`. Note: newer Kasa hardware uses the KLAP protocol, which this does not speak.
- `src/main.cpp` — boot flow (WiFi → saved device from NVS via `Preferences` namespace `kasa`, else discover for 30s and save), button handling (short press = toggle; 5s hold = clear NVS + rediscover, latched so the release doesn't also toggle), 24h `ESP.restart()`.
- Pairing recovery: `trySavedDevice()` requires the saved `deviceId` to match what the address answers with, so a DHCP reassignment can't leave the button toggling a different device. `handleToggle()` escalates retry → rediscover → retry, then clears `paired`; `loop()` retries discovery every 60s while unpaired using a short 5s window (the 30s window is only for boot and manual pairing). Discovery sits after the blocking WiFi-reconnect check so it never runs without a network. Deliberately no sleep/low-power mode: modem sleep is disabled (`WiFi.setSleep(false)`) and the CPU stays at 240MHz (removed — didn't work well enough). Status is serial-log only; also deliberately no LED code (removed after reliability problems — see memory).

## Hardware facts

- Board: `m5stack-atom` (ESP32-PICO-D4, 4MB flash)
- Button: GPIO39 via M5Unified's `M5.BtnA`
- RGB LED on GPIO27 exists but is intentionally unused. If LED support is ever re-added: FastLED must be initialized at the very top of `setup()`, BEFORE `M5.begin()` — M5Unified's hardware autodetect probes GPIO27 and otherwise kills all LED writes during setup on a cold boot
