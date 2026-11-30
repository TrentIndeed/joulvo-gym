# Notices for the prebuilt image

`joulvo_v0_bench_esp32s3_20lb_0.4.2_merged_0x0.bin` is one flash image for the ESP32-S3, written at offset 0x0. It holds four
parts, laid out as PlatformIO merges them: the second-stage bootloader at 0x0, the partition table at 0x8000, `boot_app0` at
0xE000 and the application at 0x10000. The application links this firmware with the libraries below. Each keeps its own licence.

| Part | Version | Licence | Copyright |
|---|---|---|---|
| This firmware: `../src/`, `../include/` | 0.4.2 (bench build) | GPL-3.0 ([../LICENSE.md](../LICENSE.md), text in `../../LICENSES/GPL-3.0.txt`) | the maker of Joulvo Gym |
| Arduino core for the ESP32 (arduino-esp32), and the `boot_app0` image that ships with it | 2.0.17 | LGPL-2.1-or-later ([licenses/LGPL-2.1.txt](licenses/LGPL-2.1.txt)) | Espressif Systems and the arduino-esp32 contributors; parts by the Arduino team |
| ESP-IDF: the bootloader, the partition table format and the precompiled IDF libraries in the Arduino core (drivers such as TWAI and USB serial, FreeRTOS port, system) | v4.4.7 | Apache-2.0 ([licenses/Apache-2.0.txt](licenses/Apache-2.0.txt)) | Espressif Systems (Shanghai) Co., Ltd. |
| Third-party components inside ESP-IDF that the application may link, among them the FreeRTOS kernel (MIT), newlib (BSD-style and other permissive licences) and TinyUSB (MIT) | as in ESP-IDF v4.4.7 | each component's own licence, listed in ESP-IDF's sources | their authors |
| ArduinoJson | 7.4.2 | MIT ([licenses/ArduinoJson-MIT.txt](licenses/ArduinoJson-MIT.txt)) | Benoit Blanchon |
| GCC runtime libraries (libgcc, libstdc++) from the Xtensa toolchain | as in espressif32 6.13.0 | GPL-3.0 with the GCC Runtime Library Exception, which allows this use | the Free Software Foundation |

**The Arduino core under LGPL-2.1.** The core is linked into the application statically. The complete source of this firmware
is in `../`, with the build settings in `../platformio.ini`, so anyone can rebuild the image, with a changed copy of the core if
they wish (`pio run -e v0_bench_esp32s3`, see [../README.md](../README.md)). The core's own source is published by Espressif
(the arduino-esp32 project, release 2.0.17), and PlatformIO fetches it for the build.

**What was changed in the image.** It is the image flashed on V0 (SHA-256
`1fbbd0b8f092570eedb70c8b59c083475b53a34ca22f3d161dc3fd758017f719`), with one change: six file paths that the Arduino core keeps
for its log messages named a user folder on the PC it was built on. That folder name was replaced by text of the same length, and
the application's checksum and SHA-256 were recomputed as esptool writes them. No code or setting changed.

The image is provided as is, without any warranty, as the licences above state. It is the bench build V0 ran: not commissioned
for general use, never load-tested, and V0 had no hardware stop switch.
