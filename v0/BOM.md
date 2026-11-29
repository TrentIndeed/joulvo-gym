# V0 bill of materials

> **Not recommended to build.** This is the list of what V0 was built from, as it stood when it was stopped on November 27, 2026. Nothing here is load-tested; every rating is a design estimate.

Bought parts only. The printed parts are in [printed-parts/](printed-parts/). The same list is in [bom.csv](bom.csv). Links are public product pages where the project's own parts lists had one; listings change, so check the part number. Prices are left out. The makers' CAD for these parts is not included: [VENDOR_CAD.md](VENDOR_CAD.md) says where each maker publishes its own.

Not on this list: the parts of the earlier spring-latch rack mount (dowel pins 3 x 18, 4 x 16 and 8 x 16, four M10 shoulder studs, shim washers, the latch spring and its guide rod, M2 and M2.5 screws), which the 10 lb test mount replaced; the motor temperature sensor, never fitted; a USB isolator for the ODrive, needed only if its USB is used.

## Motor and drive

| Item | Qty | Maker | Part number | Link | Notes |
|---|---:|---|---|---|---|
| Brushless outrunner motor, 80 mm, 50 Kv | 1 | APS (Alien Power System) | 8072S, 50 Kv |  | Its 3 phase leads are too short and were extended (WIRING.md). Its 6-wire sensor cable was not used. |
| ODrive Pro motor controller (screw-terminal version) | 1 | ODrive Robotics | ODrive Pro | [link](https://shop.odriverobotics.com/products/odrive-pro) | Firmware 0.6.12. Its USB cannot be reached in the unit; set up over CAN. |
| ODrive Pro heat spreader | 1 | ODrive Robotics |  | [link](https://shop.odriverobotics.com/) |  |
| Diametric encoder magnet, 6 x 5 mm, N45SH | 1 | ODrive Robotics |  |  | Glued to the drum shaft's right end, read by the ODrive's on-board encoder. |
| ODrive Pro connector pack (Molex Nano-Fit housings, pre-crimped leads) | 1 | ODrive Robotics | ACC-0001 |  | The 4-pin CAN plug (and the 14-pin J8 plug if a motor temperature sensor is ever added). |
| Clamp coupling, 10 mm to 12 mm, aluminium | 1 | uxcell |  | [link](https://www.amazon.com/dp/B06XB22GG1) | No torque rating; estimated to slip somewhere around 30-50 lb at the rope. |
| Aluminium spacer, 5.2 mm ID x 10 mm OD x 3 mm (motor) | 4 |  |  |  | Between the motor and the frame's motor face. |

## Drum

| Item | Qty | Maker | Part number | Link | Notes |
|---|---:|---|---|---|---|
| Round steel shaft, 12 mm, 200 mm long | 1 |  |  |  | Used uncut. |
| goBILDA 1301 round-bore hub, 12 mm bore | 2 | goBILDA | 1301-0016-0012 |  | One on the drum, one on the 27T gear. Their 4 threaded holes are drilled through to 3/16 in (made-parts/README.md). |
| Ball bearing 6001-2RS, 12 x 28 x 8 mm (plain, no flange) | 2 |  | 6001-2RS |  | In the printed bearing holders. |
| Rope, Dyneema, 1/8 in | 1 | Samson | AmSteel-Blue 1/8 in | [link](https://www.amazon.com/dp/B0B8WKH8L1) | V0 ran about 6 ft (1.8 m) on the drum, with a stopper knot in the drum and a carabiner at the handle end. |

## Level-wind

| Item | Qty | Maker | Part number | Link | Notes |
|---|---:|---|---|---|---|
| Lead screw Tr8 x 2, 200 mm, with brass flange nut | 1 |  | Tr8x2, 200 mm | [link](https://www.amazon.com/dp/B0B8RKSDJV) | Used uncut. The listing is a 2-pack. |
| Linear rail MGN15, 200 mm, with MGN15H carriage | 1 | Coavoo | MGN15 + MGN15H | [link](https://www.amazon.com/dp/B0D7CLND4B) | Used uncut. The listing holds 2 rails and 2 carriages; V0 uses 1 of each. |
| goBILDA 1309 Sonic Hub, 8 mm bore | 1 | goBILDA | 1309-0016-0008 | [link](https://www.servocity.com/1309-series-sonic-hub-8mm-bore/) | Under the 15T gear; its 4 threaded holes drilled through to 3/16 in. |
| Ball bearing MR128ZZ, 8 x 12 x 3.5 mm | 3 |  | MR128ZZ | [link](https://www.amazon.com/dp/B089GG2YCT) | Screw end tower, gear tie, left screw-end holder. |
| Thrust bearing F8-16M | 1 | uxcell | F8-16M | [link](https://www.amazon.com/dp/B07QLTXJDH) | Outside the tower. The inner one is replaced by the printed thrust ring. |
| Shaft collar, 8 mm, set screw | 1 |  |  | [link](https://www.amazon.com/dp/B08SK2LNNV) |  |
| Ball bearing 626ZZ, 6 x 19 x 6 mm | 8 | XIKE | 626ZZ | [link](https://www.amazon.com/dp/B07JHKBG4X) | 2 per roller, 2 travelling and 2 fixed rollers. |
| Shoulder bolt ISO 7379, 6 mm x 16 mm shoulder, M5 thread | 4 | uxcell |  | [link](https://www.amazon.com/dp/B0DP6ZRSTT) | The 4 roller axles. |
| Grease (PTFE) | 1 | Super Lube |  | [link](https://www.amazon.com/dp/B000XBH9HI) | Lead screw, gears, the thrust ring. |

## Exit swivel

| Item | Qty | Maker | Part number | Link | Notes |
|---|---:|---|---|---|---|
| Ball bearing 16008-2RS, 40 x 68 x 9 mm | 2 | uxcell | 16008-2RS | [link](https://www.amazon.com/dp/B07PPNVNYY) | The swivel. |
| Flanged ball bearing F6001-2RS, 12 x 28 x 8 mm | 2 | uxcell | F6001-2RS | [link](https://www.amazon.com/dp/B09BVV9BYZ) | The exit pulleys: the rope runs on their outer rings. |
| Shoulder bolt ISO 7379, 12 mm x 25 mm shoulder, M10 thread | 2 | uxcell |  | [link](https://www.amazon.com/dp/B077GX5R3H) | Pulley axles. |
| Flat washer M12, DIN 125A, 13 x 24 x 2.5 mm, stainless | 4 |  |  | [link](https://www.amazon.com/dp/B0FQHCTQ5N) | 2 on each axle shoulder. |
| Dowel pin 5 x 70 mm, stainless | 2 |  |  | [link](https://www.walmart.com/ip/5x70mm-Dowel-Pins-5-Pack-Round-Head-Flat-Chamfered-End-Dowel-Pin/1970594627) | The 2 side pins. Check the listing says stainless. |
| Dowel pin 5 x 40 mm, stainless | 2 |  |  | [link](https://www.zoro.com/zoro-select-standard-dowel-pin-5-mm-nominal-dia-40-mm-l-stainless-steel-10-pk-m555800500040/i/G3411409) | The 2 cross shafts. |

## Power

| Item | Qty | Maker | Part number | Link | Notes |
|---|---:|---|---|---|---|
| LiPo pack 5S 3300 mAh (TP3300-5SR70) | 2 | Thunder Power RC | TP3300-5SR70 | [link](https://www.thunderpowerrc.com/products/tp3300-5sr70) | In series: 10S, 42 V full. Built to order, no connector. |
| Smart BMS 10-17S, 80 A, common port, Bluetooth (wired for 10S) | 1 | JBD | SP17S005 | [link](https://www.ebay.com/itm/398016908803) | Wired with JBD's own 10S method. On V0 it sat outside the unit on cardboard. |
| MRBF terminal fuse block | 1 | Blue Sea Systems | 5191 | [link](https://www.amazon.com/dp/B0019ZBTV4) | Its stud is about 6.5 mm taller than drawn in the CAD. Comes with its M8 stud nut. |
| MRBF fuse, 40 A | 1 | Blue Sea Systems | 5176 | [link](https://www.amazon.com/dp/B0016HTXAY) | The main fuse (V0 never had the 60 A one). |
| MINI blade fuse 10 A, 58 V DC | 1 | Littelfuse | 0997010.WXN | [link](https://www.digikey.com/en/products/result?keywords=0997010.WXN) | Charge port. Common MINI fuses are 32 V: not these. |
| MINI blade fuse 3 A, 58 V DC | 1 | Littelfuse | 0997003.WXN | [link](https://www.digikey.com/en/products/result?keywords=0997003.WXN) | Regulator feed. |
| Inline MINI fuse holder, 58 V DC, 18 AWG leads | 2 | Littelfuse | 0FHM0003ZXJS | [link](https://www.digikey.com/en/products/detail/littelfuse-commercial-vehicle-products/0FHM0003ZXJS/29571868) | No room was planned for these two inside V0 (KNOWN_ISSUES.md). |
| Lever nut, 5 ports, 20-10 AWG | 2 | WAGO | 221-615 | [link](https://www.amazon.com/dp/B07CJR8MH4) | The - WAGO (star point) and the B- WAGO. The 221-615 is a 30 A UL part: fine at V0's currents, not for heavy sets. |
| XT60 panel socket, female (charge port) | 1 | Amass | XT60E-F | [link](https://www.amazon.com/dp/B09SL2MNN1) | In the rear I/O panel. |
| XT60 male lead, for the charger | 1 | Amass (or compatible) | XT60 |  | Soldered onto the charger in place of its own plug. |
| EC5 connector pair | 1 | Amass | EC5 | [link](https://www.amazon.com/dp/B08GPR7SVR) | Pack B's red lead: unplugging it is the off. The listing is a 10-pack. |
| Balance extension lead, 5S JST-XH, male to female | 2 |  |  |  | Plugged onto each pack's balance plug; the far end cut off and soldered to the BMS harness. |
| Li-ion charger, 42 V (10S), 2 A | 1 |  |  | [link](https://www.amazon.com/dp/B08JYSZX78) | Its plug replaced with the XT60 male lead. |
| 5 V step-down regulator, 5.5 A, 5-60 V in | 1 | Pololu | D42V55F5 (#5571) | [link](https://www.pololu.com/product/5571) | Powers the Pi (and the fan). |
| Fan, 40 x 10 mm, 5 V | 1 | Noctua | NF-A4x10 5V |  | Taken out at the end to make room for wires. |
| Latching push switch, 12 mm, with ring light | 1 | APIELE |  | [link](https://www.amazon.com/dp/B083QMF2J1) | Optional. Its 2 wires go to the BMS's SW socket; the BMS's switch setting stayed off, so it did nothing on V0. |

## Controls

| Item | Qty | Maker | Part number | Link | Notes |
|---|---:|---|---|---|---|
| Raspberry Pi 4 Model B | 1 | Raspberry Pi | Pi 4 Model B | [link](https://www.raspberrypi.com/products/raspberry-pi-4-model-b/) | Runs the app and the touch screen. |
| microSD card | 1 |  |  |  | For the Pi. |
| Touch screen, 4 in, 720 x 720, HDMI, capacitive | 1 | Waveshare | 4inch HDMI LCD (C) | [link](https://www.amazon.com/dp/B09QKR364V) | Its touch selector switch (on its back) must be on USB. |
| Flat HDMI cable kit, HDMI-A to 90 deg micro-HDMI, 10 cm | 1 | chenyang |  | [link](https://www.amazon.com/dp/B0HGXD92P2) | Screen to the Pi's HDMI 0. |
| Flat USB-C cable, up-angled, USB-A to USB-C, 20 cm | 1 | chenyang |  | [link](https://www.amazon.com/dp/B096YFM5QB) | Screen touch and power. A right-angle USB-C plug does not fit under V0's left cover. |
| 90 deg USB-A adapters | 1 | AreMe |  | [link](https://www.amazon.com/dp/B0C7V37X25) | Right angles at the Pi's USB-A ports. The listing is a 4-pack. |
| Teensy 4.0 microcontroller board | 1 | PJRC | Teensy 4.0 | [link](https://www.pjrc.com/store/teensy40.html) | The original controller. It died on November 26 (3.3 V shorted to ground). |
| ESP32-S3 development board (DevKitC-1 layout, ESP32-S3 N16R8) | 1 |  |  |  | Stand-in for the Teensy in V0's last tests, wired on a perfboard (WIRING.md). |
| CAN transceiver board, SN65HVD230 | 1 | Waveshare | SN65HVD230 CAN Board | [link](https://www.amazon.com/dp/B00KM6XMXO) | Between the controller board and the ODrive. |
| USB data cable, controller to Pi | 1 |  |  |  | Micro-USB right angle to USB-A right angle (Teensy); USB-C to USB-A for the ESP32-S3. |
| Perfboard, female header strips 2 x 14-pin (low profile), round-pin male headers | 1 |  |  |  | The controller socket and the CAN and regulator boards. |

## Heat-set inserts

| Item | Qty | Maker | Part number | Link | Notes |
|---|---:|---|---|---|---|
| Brass heat-set insert M2, L3 x OD 3.2 mm | 4 |  |  |  | Optional: for the earlier latch's service lid. |
| Brass heat-set insert M2.5, L4 x OD 4.0 mm | 10 |  |  |  | Board plate bosses. |
| Brass heat-set insert M3, L4 x OD 4.2 mm | 35 |  |  |  |  |
| Brass heat-set insert M4, L5 x OD 5.0 mm | 14 |  |  |  |  |
| Brass heat-set insert M5, L5 x OD 7.0 mm | 2 |  |  |  | Fixed roller bracket, for the roller bolts. |

## Fasteners

Metric, steel or stainless. Countersunk = flat head (ISO 10642), socket head = ISO 4762. Counts are for one unit as V0 ended. Hole sizes in the printed parts: inserts M2 2.9 / M2.5 3.6 / M3 4.0 / M4 4.6 mm; clearance holes about the screw + 0.45 mm.

| Fastener | Qty | Where |
|---|---:|---|
| M2.5 x 5 countersunk (ISO 10642) | 2 | charge port |
| M2.5 x 5 socket head (ISO 4762) | 5 | Pi 3, I/O panel tabs 2 |
| M2.5 x 6 socket head | 5 | screen to its 2 mounts 4, Pi 1 |
| M2.5 x 10 socket head | 4 | CAN board (an x 12 is too long here) |
| M2.5 x 12 socket head | 6 | controller perfboard 2, regulator 4 |
| M3 x 8 countersunk | 2 | screen mount legs |
| M3 x 8 socket head | 8 | WAGO bracket 2, rail carriage 4, board plate foot 2 |
| M3 x 10 countersunk | 21 | rope maze plate 6, exit clamp bars 4, cover feet 8, cover backs 3 |
| M3 x 10 socket head | 5 | fuse pad 2, rail 3 |
| M3 x 10 button head (low head) | 4 | T8 nut flange |
| M3 x 12 countersunk | 5 | ODrive bracket rear foot 1; BMS 4 (only if it goes in the right cover; not done on V0) |
| M3 x 14 countersunk | 2 | ODrive bracket front foot 1, cover back 1 |
| M3 x 16 countersunk | 4 | left end piece 1, left screw-end holder 2, cover back 1 |
| M3 x 16 socket head | 4 | bearing cheek bolts (button heads are better on the right holder) |
| M3 x 20 countersunk | 3 | exit hub |
| M3 x 25 countersunk | 4 | fan |
| M3 x 30 countersunk | 1 | screw end tower, through the rail's end hole |
| M3 x 40 countersunk | 4 | exit swivel to the fixed roller bracket |
| M3 hex nut | 20 | nut keepers 4, exit 7, left end piece 1, ODrive bracket 1, tower 1, left holder 2, BMS 4 (see above) |
| M3 washer | 5 | tower 1, BMS 4 (see above) |
| M4 x 10 socket head | 2 | top tie, front |
| M4 x 12 button head | 4 | drum hub |
| M4 x 12 socket head | 4 | ODrive heat spreader |
| M4 x 14 countersunk | 10 | bearing holder feet 8, tower 2 |
| M4 x 16 button head | 8 | the 2 gears to their hubs |
| M4 x 16 countersunk | 3 | fixed roller bracket feet |
| M4 x 18 countersunk | 6 | battery-end lap 2, tower 2, top tie rear 2 |
| M4 x 20 countersunk | 1 | battery-end lap (the third lap screw cannot go in; 2 of the 3 are used) |
| M4 x 25 countersunk | 10 | motor-end land 6, rack mount 4 |
| M4 hex nut | 28 | gears 8, bearing holder feet 8, ODrive posts 4, tower 2, top tie 2, rack mount bars 4 |
| M4 nyloc nut | 6 | motor-end land |
| M4 washer | 10 | motor-end land 6, tower 2, top tie 2 |
| M5 x 14 socket head | 5 | motor 4 (M5 x 16 grips better; nothing longer), fuse block battery end 1 |
| M5 hex nut | 1 | fuse block battery end, in the pocket under the floor |
| M5 fender washer | 1 | fuse block battery end |
| M10 nyloc nut | 2 | pulley axles |
| M10 washer | 2 | pulley axles |

## Wire and consumables

Lengths and gauges per wire are in [WIRING.md](WIRING.md).

| Item | For |
|---|---|
| Silicone wire 10 AWG, red and black | pack lead, ODrive DC+ / DC-, motor lead extensions |
| Silicone wire 18 AWG, red and black | charge port -, regulator feed and VIN, ground link |
| Silicone wire 20, 22, 24 and 26 AWG, red and black (26 AWG in 4 colours) | Pi 5 V, controller and CAN wiring, fan |
| Heat-shrink crimp ring terminals: #10 (M5) and 5/16 in, for 12-10 AWG and 22-18 AWG | fuse block |
| Wire ferrules for 10-12 AWG | ODrive terminal block |
| Heat shrink tubing; 1 x 3 Dupont housing and crimp pins | Pi 5 V on its header pins 2 and 6 |
| Cable ties, 3M VHB tape, masking tape | WAGO, fuse holders, loose leads |
| EVA foam sheet, 1 mm and 2 mm (or the printed TPU pads) | under and between the packs; over the live nut pocket |
| Clear RTV silicone | encoder magnet |
| Filament: PETG (the early plates were PLA); TPU 95A optional for the pads | printed parts |
| Solder 63/37 rosin core about 0.8 mm, no-clean rosin flux | all solder joints |

## Tools

- Soldering iron with temperature control and chisel tips about 2.4 mm and 3.2 mm; heat-set insert tips
- Crimper for heat-shrink ring terminals; ferrule crimper
- Multimeter (volts, ohms, continuity beep)
- Hex keys (1.5, 2, 2.5, 3, 4 mm; a ball-end key for the top tie), small screwdrivers
- M5 tap (traveller roller bolt holes)
- Drills: 3/16 in (hub holes), 3.4 mm and an 8 mm bit turned by hand (left holder holes and countersinks), 1/4 in and 6 mm (clearing printed holes by hand), 5.5 mm (motor holes if tight)
- File (the left holder's flat), knife, sandpaper
