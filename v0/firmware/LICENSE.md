# Licence

Copyright (c) 2026 the maker of Joulvo Gym.

The firmware in this folder (`src/`, `include/`, `test/`, `tools/`, `platformio.ini`) is free software under the GNU General
Public License v3.0 (GPL-3.0). The full text is in [../LICENSES/GPL-3.0.txt](../LICENSES/GPL-3.0.txt). You may use, study,
change and share it; if you distribute it or a changed version, publish the source under the same licence and keep the notices.

It comes with no warranty, as the licence states. It has never been load-tested and is not commissioned for general use: see
[README.md](README.md).

Not covered by this licence:

- `test/fixtures/odrive-pro-0.6.12-1-flat_endpoints.json` is ODrive Robotics' published endpoint list for the ODrive Pro,
  firmware 0.6.12-1 (where it came from: `test/fixtures/SOURCES.md`). It is used only by the tests.
- The libraries and toolchains PlatformIO fetches at build time (ArduinoJson, the Teensy and ESP32 Arduino cores, FlexCAN_T4)
  are not included here and keep their own licences.
- The names Joulvo, Joulvo Gym and Kinetiq and their logos are not licensed: see the repository's `LICENSE.md`.
