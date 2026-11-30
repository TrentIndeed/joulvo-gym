# V0 trainer firmware (bench build 0.4.2)

> **Not commissioned for general use. Never load-tested. No hardware stop switch was fitted on V0.**
>
> This is the bench program V0 ran in its last tests, at 20 lb and less, with the rope pulled by hand. The bench build marks
> itself "commissioned" only so that it could run on V0; that is not a commissioning of any machine. Its off was the Stop button
> on the screen, the motor drive's own watchdog, and pulling a battery plug with the rope still. A fault cuts the pull to zero at
> once, which can throw you (see [../KNOWN_ISSUES.md](../KNOWN_ISSUES.md), section 2). Building V0 is not recommended.

## What it is

The controller program between V0's Raspberry Pi and its motor drive. It runs the resistance (the force curves, the ramp, rep
counting, Find zero, let-go detection) and every safety check, and it talks to the drive over CAN. The Pi app sends it settings
and commands over USB and shows its telemetry; the Pi cannot raise its limits.

It was written for a Teensy 4.0. V0's Teensy died on November 26, 2026, and V0's last tests ran this same program on an
**ESP32-S3 development board** standing in for it (environment `v0_bench_esp32s3`). Only the hardware layer differs
(`include/hw_esp32c3.h`: the ESP32's own CAN controller, its USB serial port and the pins); the control and safety code is the
Teensy's.

The chain on V0:

```text
Raspberry Pi 4 (app server + kiosk on the 4 in HDMI touch screen)
   | USB serial (the ESP32-S3's port marked USB)
ESP32-S3 running this firmware
   | 3.3 V logic: TX, RX, 3V3, GND
SN65HVD230 CAN transceiver board
   | CAN H / CAN L / CAN GND, 250 kbit/s
ODrive Pro (node 0)  ---  APS 8072S motor  ---  rope drum
```

The Pi app is in [../pi-app/](../pi-app/). The wiring as built is in [../WIRING.md](../WIRING.md) ("Control links").

## ESP32-S3 pins

The board on V0 was a copy of Espressif's ESP32-S3-DevKitC-1 (ESP32-S3 N16R8, two USB-C ports). The pins are set in
`include/hw_esp32c3.h` under `CONFIG_IDF_TARGET_ESP32S3`:

| Function | ESP32-S3 pin | Goes to |
|---|---|---|
| CAN TX | **GPIO2** (on the header with GND at the antenna end: 5th pin) | the CAN board's TX (the transceiver's D input) |
| CAN RX | **GPIO1** (same header, 4th pin) | the CAN board's RX (the transceiver's R output) |
| Stop input | GPIO6 (other header, 6th pin) | set up as an input with pull-up (closed = LOW), but **not read** by the bench build (`stopLoop = false`). On V0 it was tied to ground |
| CAN board power | 3V3 (other header, 1st pin) and GND (GPIO1's header, 1st pin) | the CAN board's 3.3 V and GND |
| Pi link | the USB-C port marked **USB** (the chip's own USB serial, Espressif 303a:1001) | the Pi |

Use a CAN transceiver with 3.3 V logic; never connect CAN H or L to the board directly. On the Pi the port appears as
`/dev/serial/by-id/usb-Espressif_USB_JTAG_serial_debug_unit_<the board's MAC address>-if00`. The other USB-C port (marked UART or
COM, a USB-serial chip) is for flashing only; the app does not use it.

On a Teensy 4.0 (environments `teensy40` and `v0_bench`) the pins are CAN1 TX pin 22, RX pin 23, stop input pin 2.

## Build and flash

You need [PlatformIO](https://platformio.org/) (`pip install platformio`). The first build downloads the ESP32 platform
(espressif32 6.13.0, Arduino-ESP32 2.0.17) and ArduinoJson 7.4.2.

```sh
cd v0/firmware
pio run -e v0_bench_esp32s3                                   # build
pio run -e v0_bench_esp32s3 -t upload --upload-port <port>     # build and flash
```

- `<port>` is the board's serial port on your computer (`COM5`, `/dev/ttyACM0`, `/dev/ttyUSB0` ...). Either USB-C port works for
  flashing. Through the UART port the board resets into its loader by itself. Through the USB port, if the upload does not start:
  hold BOOT, tap RST, let go of BOOT, and run the upload again.
- Afterwards, connect the Pi to the port marked **USB**. That is the port the app talks to, and it also powers the board.
- Flashing from the Pi itself: stop the app first (`sudo systemctl stop kinetiqgym`), because it holds the serial port.
- `pio run` with no `-e` builds `teensy40`, the locked default build, not V0's.

The images land in `.pio/build/v0_bench_esp32s3/`.

### The prebuilt image

[`prebuilt/joulvo_v0_bench_esp32s3_20lb_0.4.2_merged_0x0.bin`](prebuilt/) is the image V0 ran in its last tests, so you can
flash it without building. Its version string reads `0.4.2-v0-bench-20lb-letgo`, and its application was built from the
same `src/` and `include/` as here (a new build will not match it byte for byte: build tools stamp their own hashes). Its only change from the flashed file: six file paths that the Arduino core
keeps for its log messages named a user folder on the build PC, and that name was replaced by text of the same length, with the
image's checksum and hash recomputed ([prebuilt/NOTICES.md](prebuilt/NOTICES.md)).

| | |
|---|---|
| SHA-256 | `454aebad6bad35a5fa7c0b2803d0948c1c1556f9d13067010077f026d06328dd` |
| Size | 376,608 bytes |
| Flash offset | `0x0` (one merged image: bootloader at 0x0, partition table at 0x8000, `boot_app0` at 0xE000, the application at 0x10000) |
| Flash settings in the image | DIO, 80 MHz, 8 MB (V0's board had 16 MB; any ESP32-S3 board with 8 MB or more) |

Flash it with esptool (it comes with PlatformIO, or `pip install esptool`), through the board's **UART** port:

```sh
esptool.py --chip esp32s3 --port <port> --baud 460800 write_flash 0x0 joulvo_v0_bench_esp32s3_20lb_0.4.2_merged_0x0.bin
```

Check the file first (`sha256sum`, or `certutil -hashfile <file> SHA256` on Windows) against the SHA-256 above. Then connect the Pi
to the port marked **USB**, as above. The licences of the libraries inside the image are in
[prebuilt/NOTICES.md](prebuilt/NOTICES.md).

### The environments in `platformio.ini`

| Environment | Board | What it is |
|---|---|---|
| `v0_bench_esp32s3` | ESP32-S3-DevKitC-1 | **The build V0 last ran** (0.4.2, flashed November 27, 2026) |
| `v0_bench` | Teensy 4.0 | The same bench program on the Teensy it was written for (V0 ran earlier versions of it before the Teensy died) |
| `v0_bench_xiao_c3` | Seeed XIAO ESP32-C3 | The same bench program for another stand-in board, built but not used in V0's tests |
| `teensy40` | Teensy 4.0 | The locked default build: `commissioned = false`, 3 lb, it cannot arm. Not V0's build |

All four build from the files here; only `v0_bench_esp32s3` is the V0 build.

### Tests

The control core is plain C++ and is tested on a computer, without a board:

```sh
pio pkg install -e v0_bench_esp32s3          # or any build: puts ArduinoJson in .pio/libdeps
python tools/test_native.py                  # needs g++ or clang++; or: --zig path/to/zig
python tools/test_cross_profiles.py          # the firmware's force curves against the Pi app's (needs ../pi-app)
python test/test_endpoints.py                # the endpoint-ID generator
```

`test/native/bench.cpp` and `test/native/letgo.cpp` are compiled with `-DKINETIQ_V0_BENCH`, so they test the V0 bench limits.
Passing tests are software evidence only: they say nothing about wiring, timing under load or a safe pull.

## Limits in the V0 bench build

Read from `include/commissioning.h` (the `KINETIQ_V0_BENCH` branch) and `include/control_core.h`.

| What | Value | Fault name, or where it is set |
|---|---|---|
| Version string | `0.4.2-v0-bench-20lb-letgo` | `commissioning::FIRMWARE` |
| Pull (force) limit | **20 lb** (`maxForceLb` and `testingMaxForceLb`). A build without a motor temperature sensor and a stop switch may not go over 20 lb (`Limits::UNFITTED_MAX_LB`) | `profile_limits`, `cannot_adjust` |
| Pull while the rope comes in | up to 20 lb (`returnPullLb`), to make up for friction | |
| Drive torque limit | **1.65 N·m** (20 lb at the rope is 1.553 N·m). Written to the ODrive's `torque_soft_max` / `torque_soft_min` and read back before every start | `torque_limit`, `arm_timeout` |
| Rope radius | 17.46 mm (1-1/4 in drum plus the rope), single layer only | `radiusM` |
| Payout direction | -1 (measured on V0) | `payoutSign` |
| Travel | 1.6 m from the zero while the rope's far end is not set (V0's app never set it, so 1.6 m was V0's limit); with the end set (`rope_end`, up to 3.0 m), 10 cm past it. 4 cm inside the zero also faults | `travel_limit` |
| Speed | 1.2 m/s | `overspeed`; a position jump bigger than that speed allows: `encoder_jump` |
| Ramp | the setting moves at 3 lb/s (0.5 to 10 lb/s settable); the pull follows the curve at up to 40 lb/s; it builds over the first 4 cm from the exit (1 to 15 cm settable) | `rampLbPerSecond`, `quickLbPerSecond`, `softStartM` |
| Reeling in | the pull eases off from 0.5 m/s and is zero at 0.9 m/s | `letGoStartMps`, `letGoEndMps` |
| Let go | a rope coming in faster than a free rope would (three levels, medium by default; 2.2 kg drum-and-handle estimate) drops the set's pull for good; the rope is then pulled home at most 4 lb and 0.2 m/s, held back by up to 4 lb above 0.25 m/s, until it is home, still for 1.2 s, pulled out 5 cm, or 30 s; then disarmed | `letGoMassKg`, `namespace letgo` |
| Find zero | the drive's own speed control reels in at 4 cm/s (8 cm/s while more than 30 cm from a known zero), with the torque capped at **7 lb** of pull (0.54 N·m). The developer setting `home_force` sets 1 to 20 lb (never over 1.65 N·m); it is forgotten at every restart. It starts only with the rope still (under 2 cm/s). The zero is set when the rope stops (under 1 mm in 1.5 s) after at least 5 mm in, or when the drive pushes at 85 % of its cap for 1.5 s with the rope not moving (the carabiner already at the exit) | `homeByVelocity`, `homeForceMaxLb`, `homing::speed` |
| Find zero time and travel | 90 s; 3.0 m reeled in; 15 mm paid out; 0.25 m/s; under 5 mm in after 6 s | `home_timeout`, `home_travel_limit`, `home_wrong_direction`, `home_overspeed`, `home_no_motion` |
| Battery voltage | 33 to 43.5 V (a 10S pack) | `bus_voltage` |
| Temperature | drive (FET) 70 °C. The motor temperature is not checked: V0 had no motor sensor | `temperature` |
| Pi heartbeat | at least one every 750 ms while the motor is on | `host_timeout` |
| CAN feedback | heartbeat, encoder, bus voltage, temperatures and errors each newer than 250 ms; version and watchdog read-backs newer than 2 s | `stale_can`, `drive_version`, `drive_watchdog` |
| Drive watchdog | must be enabled on the ODrive with a timeout of 0.05 to 0.3 s (V0: 0.25 s), read back over CAN. It stops the motor if this board stops talking | `drive_watchdog` |
| ODrive firmware | **0.6.12** (CANsimple protocol 2), hardware 4.4.58 (ODrive Pro). V0's drive ran 0.6.12-1; CAN reports only the 0.6.12 part, so check the patch level yourself. Any other version is refused, and the endpoint IDs in `include/odrive_endpoints_v0.h` are for 0.6.12-1 | `drive_version` |
| CAN | classic CAN, 250 kbit/s, node 0, 11-bit IDs | `commissioning::CAN_BITRATE`, `NODE_ID` |
| Timing | control loop 1 kHz (a gap over 20 ms faults); torque or speed to the drive every 10 ms; telemetry 50 lines a second while the motor is on, 20 otherwise | `control_deadline` |
| USB serial | newline-delimited JSON, lines up to 4096 bytes; a bad line while the motor is on faults. The 115200 setting is ignored by the S3's USB port | `serial_protocol` |

**What blocks arming** (Start in the app). The firmware arms only when all of these hold: the limits above are valid; the ODrive
answers with the right firmware and hardware, its watchdog is on and in range, and all its readings are fresh; it reports no error
and is idle; the voltage and temperature are in range; the rope is still (under 2 cm/s) and inside its travel; a Find zero has set
the zero since the last restart or fault; the asked resistance and travel are within the limits; and the torque limits it writes to
the drive read back within 0.5 s. A Find zero needs the same, except the zero and the travel check.

**After a fault** the board asks the drive for zero torque and idle, forgets the zero and stays in fault. Clear (reset) works only
when the cause has gone; it also clears the drive's latched error, never starts the motor, and Find zero is needed again. The
advanced training modes are compiled in but disabled (`ADVANCED_COMMISSIONED = false`).

`forceLb` in the telemetry is the pull worked out from the asked torque, not a measurement. On V0 a crane scale read less than the
setting (about 7 lb pulling out at a 10 lb setting) and the cause was not found ([../KNOWN_ISSUES.md](../KNOWN_ISSUES.md), section 5).

## The drive's own settings

This firmware never calibrates the ODrive, never saves its settings and never changes its limits other than the torque limit
above. Set the drive up first, with `odrivetool` or over CAN. What V0's drive had, from the build notes (a record, not a
recommendation):

| Setting | V0 |
|---|---|
| CAN | 250 kbit/s, node 0; heartbeat every 100 ms, encoder every 10 ms (this firmware needs at most 100 and 20 ms) |
| Watchdog | on, 0.25 s |
| Motor | APS 8072S, 7 pole pairs, torque constant 8.27 / 50 Kv = 0.1654 N·m/A, current soft limit 15 A, hard limit 30 A |
| Encoder | the ODrive Pro's own magnetic encoder, magnet on the drum shaft's end. The normal offset calibration failed ("pole pairs do not match") because the magnet was off centre; a longer scan (`calib_scan_distance` 22, about 3 turns) passed ([../KNOWN_ISSUES.md](../KNOWN_ISSUES.md), section 6) |
| Speed | `vel_limit` 14 turns/s, `vel_gain` 0.6, `vel_integrator_gain` 0.8 (Find zero uses the drive's speed control) |
| Battery | under-voltage trip 33 V, over-voltage trip 43.5 V |
| Motor thermistor | off (none fitted) |

## The serial protocol, in short

Each line from the Pi is `{"v":1,"seq":<rising number>,"op":...}`; the board answers `{"v":1,"type":"ack","seq":...,"ok":...}`
and sends telemetry lines (`"type":"telemetry"`) by itself. Operations: `hello` (version, limits and capabilities; never starts
anything), `configure` (a resistance profile, only while stopped), `adjust` (a new resistance or curve during a set), `home`
(Find zero), `arm` (start a set), `heartbeat`, `stop` (accepted even with an old sequence number), `reset`, `home_force`, `feel`,
`friction`, `rope_end`, and `configure_v2` (the disabled advanced modes). There is no manual `zero`. The full description is in
[../pi-app/docs/CONTRACT.md](../pi-app/docs/CONTRACT.md).

## Files

| Path | What |
|---|---|
| `src/main.cpp` | The program: USB serial, CAN, the loop |
| `include/control_core.h` | The control and safety core: limits, Find zero, let go, force curves, rep counting |
| `include/commissioning.h` | The limits of each build (V0's under `KINETIQ_V0_BENCH`) |
| `include/hw_esp32c3.h` | The ESP32-C3 and ESP32-S3 hardware layer |
| `include/cansimple.h`, `include/wire_protocol.h` | ODrive CANsimple messages; the JSON messages from the Pi |
| `include/odrive_endpoints_v0.h` | ODrive Pro 0.6.12-1 endpoint IDs (watchdog, thermistor, torque limits). `odrive_endpoints.h` holds zeros, which keep the default build from arming |
| `include/advanced_core.h`, `include/advanced_wire.h` | The advanced training modes (disabled) |
| `test/` | Native tests and the endpoint-list fixture |
| `tools/` | Test runners and `extract_endpoints.py`, which writes the endpoint header from an ODrive release's `flat_endpoints.json` |
| `prebuilt/` | The image V0 ran, ready to flash, with the licences of the libraries inside it (`NOTICES.md`, `licenses/`) |

Licence: GPL-3.0, see [LICENSE.md](LICENSE.md). The prebuilt image also holds libraries under their own licences: see
[prebuilt/NOTICES.md](prebuilt/NOTICES.md).
