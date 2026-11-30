# V0 wiring, as built

> **Not recommended to build.** V0 was stopped on November 27, 2026, mainly because of its wiring (see
> [KNOWN_ISSUES.md](KNOWN_ISSUES.md)). Nothing here is load-tested; every rating is a design estimate. The packs hold enough
> energy to start a fire and the fuse block's battery end is live whenever a pack is plugged in.

This is how V0 was wired when it was stopped, with each wire's gauge, colour, cut length and ends where they are known. Lengths
are "about": V0's wires were cut loose, so hold each wire along its route before you cut it. The step-by-step version is in
[BUILD.md](BUILD.md) (steps 113-174), with drawings in [docs/fig/](docs/fig/). The control software and firmware are not part of
this release.

## What was temporary

V0 never reached a tidy, final harness. At the end:

- **The controller was an ESP32-S3 development board on a perfboard**, wired with plain wires, standing in for the Teensy 4.0
  that died on November 26. A new Teensy was planned; it never went in.
- **The BMS and the B- lever nut sat outside the unit**, on cardboard beside the pack bay. There was no room for the B- lever
  nut inside, and the BMS was never bolted into the right cover.
- **The Pi's 5 V came from the regulator on thin push-on jumper leads** on its header pins. They were too weak (see
  [The 5 V supply](#the-5-v-supply)).
- **The 40 mm fan was taken out** to make room for the two inline fuse holders' wires, and the covers still did not close fully.
- **Earlier bench tests** ran with the controller, CAN board, regulator, Pi and BMS on the desk, on a breadboard and loose boards,
  with wires about 1.5 ft (450 mm) long to the unit, and the Pi on its own USB-C supply.
- **The ODrive was set up over CAN**, because its USB socket cannot be reached once it is in the unit (the lead screw's holder is
  about 5 mm in front of it).

## Overview

```
 pack A (5S) --series link-- pack B (5S)  = 10S, 42.0 V full
   |  black                     | red
   |                            EC5 plug (the off)
 B- lever nut <-- BMS B- (2 blue)      |
                                pack lead 10 AWG
 BMS C- (2 black) --> - WAGO          |
                       |        Blue Sea 5191 battery-end bolt --+-- 10 A fuse -- XT60 charge port +
                       |              |                           |
                       |        40 A MRBF fuse                     |
                       |              |  stud                      |
                       |              +-- 10 AWG --> ODrive DC+    |
                       |              +-- 3 A fuse --> 5 V regulator --> Pi (pins 2, 6), fan
                       +-- 10 AWG --> ODrive DC-
                       +-- charge port -
                       +-- ground link --> regulator GND --> controller GND --> CAN GND (one star point)

 Pi --USB--> controller (Teensy 4.0, later ESP32-S3) --3.3 V logic--> SN65HVD230 CAN board --CAN H/L/GND--> ODrive J9/J13
 Pi --flat HDMI + USB-C--> 4 in touch screen
 ODrive --A/B/C--> motor; the encoder magnet on the drum shaft is read by the ODrive's on-board sensor
```

## The power path

| From | To | Wire | Cut length | Ends |
|---|---|---|---|---|
| Pack A's red | pack B's black (series link) | the packs' own leads | as they are (add 10 AWG if short) | soldered side by side, heat shrink |
| Pack B's red | female EC5 | the pack's own lead | as it is | soldered into the EC5 cup |
| Male EC5 (pack lead) | fuse block battery-end bolt | 10 AWG red | 200 mm (8 in) | EC5; yellow #10 (M5) heat-shrink crimp ring |
| Fuse block stud | ODrive DC+ (4th screw from A) | 10 AWG red | 90 mm (3-1/2 in) | yellow 5/16 in crimp ring on the stud; ferrule |
| - WAGO port 5 | ODrive DC- (2nd screw from A) | 10 AWG black | 130 mm (5 in) | bare 12-14 mm in the lever nut; ferrule |
| Pack A's black | B- WAGO port 1 | the pack's own lead | as it is | bare, 1/2 in stripped |
| BMS B- (2 blue leads) | B- WAGO ports 2 and 3 | the BMS's own leads | 180 mm (7 in) each | bare, 1/2 in stripped |
| BMS C- (2 black leads) | - WAGO ports 4 and 2 | the BMS's own leads | 180 mm (7 in) each | bare, 1/2 in stripped. Connected last |

- **Fuse block:** Blue Sea 5191 MRBF block with a Blue Sea 5176 40 A fuse, rated 58 V DC. On the battery-end bolt (M5 x 14
  socket head into an M5 nut in a pocket under the floor), bottom to top: the M5 fender washer, the charge port's ring, the pack
  lead's ring, the screw head. On the stud: the fuse, the DC+ ring, the regulator feed's ring, the block's M8 nut (75 in-lb at
  most). The bar and the battery-end bolt are pack + whenever pack B's plug or the charger is in, fuse or no fuse; the stud is
  live only through the fuse. The bolt's tip is flush with the unit's underside: V0 covered its pocket with 2 mm foam and two
  layers of tape, and the unit was never set on metal.
- **Fuse rating:** V0 ran the 40 A fuse. The metal design this came from calls for 60 A (Blue Sea 5178); V0 never had one.
- **The off:** unplug pack B's EC5 with the rope still, and unplug the charger too if it is in (the charger feeds the same bar).
  There is no stop switch.
- **ODrive terminal block** (Same Sky TB005-762-05BE): 5 screws, in order **A, DC-, B, DC+, C**, counting from A at the
  J8 (encoder and hall) end. The wire goes in from the side through a window 3.4 mm wide by 4.6 mm tall; strip 8 mm, ferrule,
  M3 slot screw to 0.5 N·m. A 10 AWG ferrule is at the window's limit: try one first. The ODrive cannot take reversed polarity.
  Before pack B is ever plugged in, beep the fuse stud to the DC+ screw and - WAGO port 5 to the DC- screw (steady beep), then
  the stud to the - WAGO (a short beep that dies away is the capacitors; a steady beep is a short).
- **Lever nuts:** WAGO 221-615, 5 ports, 20-10 AWG, strip 12-14 mm, one wire per port, tug each one. They and the ODrive's block
  are 30 A UL parts: fine at V0's currents, not checked for heavy sets.

### The - WAGO, port by port

| Port | Wire |
|---|---|
| 1 | ground link to the regulator's ground run (18 AWG black) |
| 2 | BMS C- (one of its 2 black leads) |
| 3 | charge port - (18 AWG black) |
| 4 | BMS C- (the other black lead) |
| 5 | ODrive DC- (10 AWG black) |

## The packs and the BMS

- **Packs:** 2 x Thunder Power TP3300-5SR70 (5S, 3300 mAh) in series: 10S, 42.0 V full. Before joining them, each read
  17.5-21 V at its balance plug; joined, 35-42 V from pack B's plug to a BMS B- pad. A foam pad under pack A, a 2 mm EVA sheet
  between the packs, 1 mm pads under the straps. Every bare lead end stays taped until it is connected.
- **BMS:** JBD SP17S005 (17S board, 80 A, common port, Bluetooth), wired for 10 cells with JBD's own 10S method. Order: B- first,
  then the balance harness (small plug into BC17 first, then the big one into BC0 within 5 seconds), then C- last. With only B-
  and C- connected it passes no power. Nothing is soldered to the board itself.
- **Balance leads:** a 5S JST-XH extension (male to female) on each pack's balance plug, its far end cut off and soldered to the
  BMS harness wires, each joint in heat shrink. Pack colours from the black end: black, white, blue, orange, yellow, red. Go by
  position from the black wire and meter each one: an extension's own colours may differ.

| Harness wire | Joins |
|---|---|
| B0 | pack A black |
| B1 | pack A white |
| B2 | pack A blue |
| B3 | pack A orange |
| B4 | pack A yellow |
| B5 | pack A red |
| (none) | pack B black: taped off (it is the same point as B5, through the series link) |
| B6 | pack B white |
| B7 | pack B blue |
| B8 | pack B orange |
| B9 and B16 | pack B yellow, all three in one joint |
| B10 to B15 | not used: each cut about 1 in from its plug, heat shrink on each end on its own |
| B17 | pack B red (the top of the pack) |

  Check before the plugs go in, both extensions on their packs: from B0, each wire reads about 4 V more, up to B8; B9 and B16
  read the same, about 4 V above B8; B17 reads the whole pack, 35-42 V.
- **Temperature probes:** the BMS's NTC plug carries 2 probes (4 wires); one taped to each pack's lead end.
- **BMS settings used** (in JBD's phone app; calculated, not bench-tested): 10 cells; cell over-voltage 4.25 V for 2 s, release
  4.15; pack over-voltage 42.5 V; cell under-voltage 3.0 V for 2 s, release 3.3; pack under-voltage 30 V, release 33; charge
  over-current 20 A, longest delay; charge only between 0 and 45 °C; balance from 3.95 V; discharge over-current and
  short-circuit as delivered.
- **Power button:** the rear panel has a hole for a 12 mm latching switch, whose 2 wires (26 AWG, 170 mm, a 2-pin HY2.0 plug)
  would go to the BMS's SW socket. On V0 the BMS's switch setting stayed off, so the button did nothing.
- **Regen:** there is no brake resistor or regen clamp: the packs take the energy the motor sends back when the rope is let in,
  and they are charged short of full (stop at 41 V for everyday use) to leave room. If the BMS opens, or the plug is pulled,
  while the rope is running out, the bus voltage can still rise. The ODrive's bus trips saved on V0 for its bench tests were
  43.5 V (over) and 33 V (under); the build notes had planned 44.5 V and 30 V.

## Charging

| From | To | Wire | Cut length | Ends |
|---|---|---|---|---|
| XT60E-F port + | 10 A inline fuse holder | the holder's own 18 AWG lead | as it is | soldered in the port's + cup, heat shrink over the cup |
| 10 A fuse holder's other lead | fuse block battery-end bolt | the holder's own lead, or 18 AWG red added | about 1 in of slack | red #10 (M5) crimp ring, under the pack lead's ring |
| XT60E-F port - | - WAGO port 3 | 18 AWG black | 150 mm (6 in) | soldered in the port's - cup; bare in the lever nut |

- The port is only for charging: the motor's current never passes through it. The 10 A fuse stays out except while charging.
- The holder's lead to the battery end is live and unfused whenever pack B is plugged in: keep it short, away from sharp edges and
  the drum, and tie it down.
- Charger: 42 V (10S), 2 A, its own plug cut off and an XT60 male lead soldered on (meter which wire is + first). Port first,
  then the wall; wall first, then the port when done. Stay close, never charge below freezing, stop at 41 V for everyday use.

## The 5 V supply

| From | To | Wire | Cut length | Ends |
|---|---|---|---|---|
| Fuse block stud | 3 A inline fuse holder | 18 AWG red | 130 mm (5 in) | red 5/16 in crimp ring on the stud, on top of the DC+ ring; soldered to the holder's lead |
| 3 A fuse holder | regulator VIN | 18 AWG red | 330-370 mm | soldered at VIN |
| - WAGO port 1 (ground link) | regulator ground run | 18 AWG black | 435-480 mm (cut 19 in) | bare in the lever nut; soldered once on the regulator board |
| Regulator 5 V | Pi header pin 2 | 20 AWG red | 145-180 mm | Dupont 1 x 3 housing on pins 2, 4, 6 (pin 4 empty) |
| Regulator ground | Pi header pin 6 | 20 AWG black | 165-200 mm | same housing |
| Regulator 5 V and ground | fan red and black | 24 AWG red and black | 435-480 mm | soldered to the fan's own lead; its yellow speed wire taped back. Fan later removed |
| Regulator 5 V | (Teensy's 5 V pin: never connected) | 22 AWG red | 80-110 mm | taped off |
| Regulator ground run | controller board's ground row | 22 AWG black | 90-120 mm | soldered |

- Regulator: Pololu D42V55F5 (5-60 V in, 5 V, 5.5 A), on its own perfboard, using VIN, GND and VOUT only. It gets hot.
- Check the 5 V before any load: packs 35-42 V, 3 A fuse in, about 5 V (4.85-5.15) between the 5 V and ground runs, then fuse
  out again.
- Unplug the Pi's own USB-C supply for good before its header pins are fed: two supplies must not meet. Nothing protects the Pi
  on these pins.
- **What went wrong:** on the thin push-on jumpers to pins 2 and 6, the Pi's 5 V dipped again and again (7 or more dips of 4-18 s
  in one night, each dropping its Wi-Fi), the Pi rebooted itself at least twice, and later it reported under-voltage even idle.
  It is the main suspect in the fault that dropped the pull mid-set. Use short, thick, soldered leads or a locking connector, and
  check the voltage at the Pi's pins while it draws 3 A.

## Motor

| From | To | Wire | Cut length | Ends |
|---|---|---|---|---|
| Motor lead (yellow) | ODrive A | the motor's own lead plus a soldered extension | route about 310-350 mm; measure | ferrule |
| Motor lead (black) | ODrive B | same | same | ferrule |
| Motor lead (red) | ODrive C | same | same | ferrule |

- The APS 8072S's 3 leads do not reach the terminal block, so each got a soldered extension in silicone wire at least as thick
  as the lead (10 AWG, or 12 AWG only if the motor's own leads are 12 AWG or thinner): heat shrink on first, strip 12 mm, twist
  side by side, solder right through, shrink, 2 layers if you have them, pull-test. The 3 joints sit at different places along
  the route, out of bends and away from anything that turns.
- Any lead on any of A, B, C (the colours are not + and -; no motor lead goes on DC+ or DC-). If they are swapped after
  calibration, calibrate again.
- The motor's 6-wire sensor plug was never identified and not connected. No motor temperature sensor was fitted.

## Control links

| Link | Wiring | Notes |
|---|---|---|
| Pi to screen, video | flat HDMI cable kit: slim HDMI-A plug in the screen, 90 deg micro-HDMI in the Pi's HDMI 0 | |
| Pi to screen, touch and power | up-angled flat USB-C to USB-A cable, about 140-200 mm, right-angle adapter at the Pi | The screen's touch selector switch (on its back) must be on **USB**, then replug its USB-C |
| Pi to controller | USB data cable (micro-USB for the Teensy; the ESP32-S3's port marked USB, not UART) | USB serial. The controller is powered from this USB |
| Controller to CAN board | 4 wires, 26 AWG, about 60 mm cut: 3.3 V, GND, TX, RX | Teensy: 3.3V pin to the board's 3.3V, GND to GND, pin 22 (CTX1) to CAN TX, pin 23 (CRX1) to CAN RX. ESP32-S3: 3V3, GND, GPIO2 to CAN TX, GPIO1 to CAN RX |
| CAN board to ODrive | CAN H and CAN L twisted, CAN GND alongside, about 360-400 mm | ODrive J9 or J13 (Molex Nano-Fit 4-pin, housing 105308-1204): pin 2 CAN_H, pin 4 CAN_L, pin 3 CAN GND, pin 1 (12 V in) empty. A JST-GH cable does not fit the Pro |

- **CAN bus:** 250 kbit/s, ODrive node 0. A 120 ohm terminator at each end: fixed on the SN65HVD230 board, and the ODrive's TRM
  lever (the top lever of the small 2-lever switch by its CAN headers) on. The bottom lever stays on RUN. Everything off, plug in:
  CAN H to CAN L reads about 60 ohm. About 120: TRM is off or a wire isn't connecting. Near zero: H and L touch somewhere.
- **CAN GND** goes in the hole beside the controller's GND on its perfboard, bridged to it. Never connect CAN H or L to the
  controller directly.
- **Stop input:** the controller's stop input (Teensy pin 2; GPIO6 on the ESP32-S3) must read ground for it to run, so it was
  tied to ground: there is no stop switch. (The bench firmware V0 ran at the end does not read this input at all: see
  [firmware/README.md](firmware/README.md).) Pin 2's jumper was 26 AWG black, 1 in, to the perfboard's ground row. There is no
  reference button either: the zero was found by reeling the rope in until its knot and carabiner stopped at the exit.
- **Teensy power:** from its USB cable. Its VIN-VUSB trace was never cut and nothing went on its VIN pin.
- **Teensy socket:** the Teensy sat on round-pin headers in female strips on its perfboard. It worked loose on its pins, which
  dropped its CAN messages and made it restart; a board that plugs in needs something holding it down.

## Grounds

- **One star point, the - WAGO.** ODrive: CAN ground must meet DC- at a single point. So exactly one ground link, 18 AWG
  black, runs from - WAGO port 1 to the regulator board's ground run; the regulator's black lead joins that run to the
  controller board's ground row, so the controller, the CAN board and the ODrive's CAN ground are one net. Inside the ODrive Pro,
  CAN GND is separate from DC-: do not add a second link.
- The Pi joins that net through its USB cable to the controller. That makes a 5 V ground loop (regulator, Pi, USB, controller,
  ground row, regulator); it carries no motor current and was left as it is.
- Flashing the controller from a PC while the ground link is in would tie the PC's ground to the packs: pull pack B's plug first.
- A PC on the ODrive's USB only through a USB isolator (ODrive: USB and DC power may only be used together with one).

## Every wire, at a glance

| Wire | Gauge, colour | Cut | Ends |
|---|---|---|---|
| Pack lead, EC5 to battery-end bolt | 10 AWG red | 200 mm (8 in) | male EC5; yellow #10 ring |
| ODrive DC+ | 10 AWG red | 90 mm (3-1/2 in) | yellow 5/16 in ring; ferrule |
| ODrive DC- | 10 AWG black | 130 mm (5 in) | WAGO; ferrule |
| Series link | packs' own leads | as they are | soldered |
| B- (pack A black, BMS 2 blue) | own leads | blue 180 mm (7 in) | B- WAGO |
| C- (BMS 2 black) | own leads | 180 mm (7 in) | - WAGO ports 4 and 2 |
| Motor leads x 3 | own leads + 10 AWG extensions | route 310-350 mm, measure | ferrules at A, B, C |
| Charge port + | 10 A holder's own lead | as it is | port cup; red #10 ring |
| Charge port - | 18 AWG black | 150 mm (6 in) | port cup; WAGO port 3 |
| Regulator feed | 18 AWG red | 130 mm (5 in) | red 5/16 in ring; 3 A holder |
| Regulator VIN | 18 AWG red | 330-370 mm | 3 A holder; VIN |
| Ground link | 18 AWG black | 435-480 mm (19 in) | WAGO port 1; regulator ground run |
| Pi 5 V / GND | 20 AWG red / black | 145-180 / 165-200 mm | regulator; Dupont on pins 2 / 6 |
| Fan 5 V / GND | 24 AWG red / black | 435-480 mm | regulator; fan lead |
| Regulator to controller ground | 22 AWG black | 90-120 mm | regulator; ground row |
| Controller to CAN board x 4 | 26 AWG | 60 mm | soldered both ends |
| Stop input to ground | 26 AWG black | 25 mm (1 in) | soldered |
| CAN H / L / GND | twisted pair + GND | 360-400 mm | CAN board terminals and controller GND; Nano-Fit 4-pin |
| Power button pair (optional) | 26 AWG x 2 | 170 mm (6-3/4 in) | switch tags; 2-pin HY2.0 plug in the BMS's SW socket |

Connector kit used for the crimps: heat-shrink crimp rings, yellow for 12-10 AWG and red for 22-18 AWG, crimped and shrunk, never
soldered. The ODrive's Nano-Fit contacts came pre-crimped in ODrive's connector pack.
