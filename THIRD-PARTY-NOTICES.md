# Third-party notices

This project uses the third-party components that follow. Each component keeps
its own license. The build gets these components from the PlatformIO registry.
This repository does not hold a copy of their source code.

## M5Unified

- Copyright (c) 2021 M5Stack
- License: MIT
- Source: https://github.com/m5stack/M5Unified

## M5GFX

M5Unified depends on M5GFX. The build pulls it in automatically.

- Copyright (c) 2021 M5Stack
- License: MIT
- Source: https://github.com/m5stack/M5GFX

## ArduinoJson

- Copyright (c) 2014-2026 Benoit Blanchon
- License: MIT
- Source: https://github.com/bblanchon/ArduinoJson

## MIT license text

The text that follows applies to M5Unified, M5GFX, and ArduinoJson.

```
Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## Arduino core for ESP32

The firmware builds against the Arduino core for ESP32
(`framework-arduinoespressif32`). PlatformIO installs this framework as a build
toolchain. The binary firmware includes parts of this framework.

- Copyright (c) Espressif Systems and the Arduino community
- License: LGPL-2.1-or-later. Parts of the framework, such as ESP-IDF, use the
  Apache-2.0 license.
- Source: https://github.com/espressif/arduino-esp32

The LGPL-2.1 gives the recipient of a binary the right to get the source code
of the library and to relink the binary with a modified version of the library.
To meet this term, keep the link to the source above with any binary that you
distribute.

## TP-Link Kasa protocol

The file `src/kasa.cpp` holds an independent implementation of the legacy
TP-Link Smart Home protocol. This implementation comes from public protocol
descriptions. The project has no affiliation with TP-Link Technologies Co.,
Ltd. TP-Link and Kasa are trademarks of their owner.
