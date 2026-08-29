# Changelog

This file records the notable changes of this project.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).
The version numbers follow [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

The section headings are: Added, Changed, Deprecated, Removed, Fixed, Security.

## How to use this file

The maintainer starts a release. To make a release, do these steps:

1. Move the entries of `Unreleased` into a new section with the new version
   number and the date, in the format `## [0.2.0] - 2026-09-01`.
2. Update the version number in `platformio.ini`, if the file holds one.
3. Add an empty `Unreleased` section at the top.
4. Commit the changes and tag the commit with `v` and the version number.

## [Unreleased]

### Added

- Firmware for the M5Stack Atom Lite that toggles a TP-Link Kasa HS200 light
  switch on the local network.
- Client for the legacy TP-Link Smart Home protocol, with the XOR autokey
  cipher, UDP discovery on port 9999, and TCP commands on port 9999.
- WiFi credentials from `.env`, put into the build by the PlatformIO pre-script
  `load_env.py`.
- Pairing that stays after a power cycle. The firmware saves the IP address and
  the device ID to NVS.
- Short press of the button toggles the light. A hold of 5 seconds erases the
  pairing and discovers again.
- Self-recovering pairing. The firmware accepts a saved address only when the
  device ID agrees. While unpaired, it discovers again every 60 seconds.
- Reboot every 24 hours.

### Changed

- The license is now MIT, in `LICENSE.md`. The earlier license was the
  Unlicense, in `LICENSE`.

### Removed

- Low-power mode and sleep mode. The device now stays awake and connected, thus
  a button press acts immediately.
- LED code. This code caused reliability problems.
