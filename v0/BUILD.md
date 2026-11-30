# Building V0, step by step

> **Not recommended to build.** V0 was stopped on November 27, 2026. Nothing here is load-tested; every rating is a design estimate. Every printed part was a fit test. Read [KNOWN_ISSUES.md](KNOWN_ISSUES.md) first.

These are V0's build steps in the order they were built, with the step numbers they had in V0's build notes. Each step lists what goes in. "Print" names a file in [printed-parts/](printed-parts/) (the table in [printed-parts/README.md](printed-parts/README.md) gives print settings and the hand fixes). Bought parts are in [BOM.md](BOM.md), the wiring in [WIRING.md](WIRING.md).

Where V0 as it ended differs from its notes, the step says so: the board plate (v3, standoffs built in), the ODrive bracket (v6), the rack mount (a plain mount for a 10 lb test in place of the spring latch), the controller board (an ESP32-S3 after the Teensy died), and the right side (never reprinted for the taller packs). Steps marked "Not done on V0" were planned and never done. The firmware V0 ran is in [firmware/](firmware/) and the Pi app in [pi-app/](pi-app/); the steps that use them point there.

"Plate N" in a step is the print plate the part came from; the parts table maps each plate to its file. "The model" is V0's CAD model, which the steps were drawn from; where the parts or wires as built differ from it, the step says so. Left and right are as seen from the front, facing the unit. Figures are in [docs/fig/](docs/fig/).

## Sections

1. [Prep: heat-set inserts, smallest first](#1-prep-heat-set-inserts-smallest-first) (steps 1-16)
2. [Bench: the battery-end piece](#2-bench-the-battery-end-piece) (steps 17-24)
3. [Bench: the drum and its bearing holders](#3-bench-the-drum-and-its-bearing-holders) (steps 25-37)
4. [Bench: the 15T gear](#4-bench-the-15t-gear) (steps 38-38)
5. [Bench: the fixed roller bracket](#5-bench-the-fixed-roller-bracket) (steps 39-40)
6. [Bench: the covers, with the screen and Pi](#6-bench-the-covers-with-the-screen-and-pi) (steps 41-46)
7. [Bench: the exit swivel](#7-bench-the-exit-swivel) (steps 47-61)
8. [The frame and the end pieces](#8-the-frame-and-the-end-pieces) (steps 62-70)
9. [The rail and the traveller](#9-the-rail-and-the-traveller) (steps 71-80)
10. [The drum goes in](#10-the-drum-goes-in) (steps 81-83)
11. [The board plate](#11-the-board-plate) (steps 84-85)
12. [The motor](#12-the-motor) (steps 86-88)
13. [The ODrive](#13-the-odrive) (steps 89-94)
14. [The level-wind](#14-the-level-wind) (steps 95-107)
15. [The fixed roller bracket and the top tie](#15-the-fixed-roller-bracket-and-the-top-tie) (steps 108-112)
16. [Soldering: the Teensy, CAN and regulator boards, and the motor leads](#16-soldering-the-teensy-can-and-regulator-boards-and-the-motor-leads) (steps 113-120)
17. [Wiring: the screen to the Pi](#17-wiring-the-screen-to-the-pi) (steps 121-122)
18. [Wiring: the fuse block, the charge port and the ODrive](#18-wiring-the-fuse-block-the-charge-port-and-the-odrive) (steps 123-128)
19. [The packs](#19-the-packs) (steps 129-137)
20. [The BMS](#20-the-bms) (steps 138-144)
21. [Wiring: the controls](#21-wiring-the-controls) (steps 145-147)
22. [Power on, the BMS settings and charging](#22-power-on-the-bms-settings-and-charging) (steps 148-150)
23. [First pull: setting up the ODrive](#23-first-pull-setting-up-the-odrive) (steps 151-154)
24. [First pull: a few pounds](#24-first-pull-a-few-pounds) (steps 155-155)
25. [Later: the motor temperature sensor](#25-later-the-motor-temperature-sensor) (steps 156-158)
26. [Later: the regulator's power and the fan](#26-later-the-regulators-power-and-the-fan) (steps 159-160)
27. [The BMS goes up into the right cover](#27-the-bms-goes-up-into-the-right-cover) (steps 161-162)
28. [The covers close over the wires, and the exit goes on](#28-the-covers-close-over-the-wires-and-the-exit-goes-on) (steps 163-174)
29. [The rack mount (the 10 lb test mount)](#29-the-rack-mount-the-10-lb-test-mount) (steps 175-184)

## 1. Prep: heat-set inserts, smallest first

### 1. M2 inserts: the motor-end piece (Plate 2), 4 in the land, for the service lid

Smallest first, so the tip changes once per size. Hold the part flat and press each insert in square with the iron, stop when it sits flush, and let the part cool before you load it.

Heat-set inserts: iron at the filament's temperature, pressed straight.

V0 as built: These 4 inserts were for the service lid of the earlier spring-latch rack mount. The 10 lb test mount V0 ended with does not use them: they are optional.

Parts and hardware:

- Print: `side_left`
- 4 x M2 heat-set insert

### 2. M2.5 inserts: the front board plate, 10 at the tops of its bosses, for the controller, CAN and regulator boards

Lay the plate flat, front face down, and press each M2.5 insert straight down into the top of its boss, flush. V0's final board plate is front_board_plate_v3: the standoffs are built in as 10 bosses, and the 10 loose printed standoffs are not used.

Parts and hardware:

- Print: `front_board_plate_v3`
- 10 x M2.5 heat-set insert

### 3. M3 inserts: the frame (Plate 1), 2 by the fuse pad and 3 for the rail

Parts and hardware:

- Print: `frame`
- 5 x M3 heat-set insert

### 4. M3 inserts: the battery-end piece (Plate 3), 2 in the bay wall, for the WAGO bracket

Parts and hardware:

- Print: `side_right`
- 2 x M3 heat-set insert

### 5. M3 inserts: the drum (Plate 18), 6 in the left flange's outer face, for the rope maze plate

Parts and hardware:

- Print: `drum_v4`
- 6 x M3 heat-set insert

### 6. M3 inserts: the fixed roller bracket (Plate 43), 4 in its front face, for the exit screws

Parts and hardware:

- Print: `fixed_roller_bracket_v3`
- 4 x M3 heat-set insert

### 7. M3 inserts: the left cover (Plate 11), 7: 3 in the back, 4 in the feet

Parts and hardware:

- Print: `cover_left_v2`
- 7 x M3 heat-set insert

### 8. M3 inserts: the right cover (Plate 12), 6: 2 in the back, 4 in the feet

Parts and hardware:

- Print: `cover_right_v2`
- 6 x M3 heat-set insert

### 9. M3 inserts: the screen frame (Plate 32), 1 in each half's leg

Parts and hardware:

- Print: `screen_mount_left`, `screen_mount_right`
- 2 x M3 heat-set insert

### 10. M3 inserts: the front board plate, 2 up into its foot from below

Parts and hardware:

- Print: `front_board_plate_v3`
- 2 x M3 heat-set insert

### 11. M3 inserts: the ODrive bracket, 1 up into its front foot from below (the rear foot takes a nut)

Press it in from below, flush; the iron's tip goes between the two little keys.

Parts and hardware:

- Print: `odrive_bracket_v6`
- 1 x M3 heat-set insert

### 12. M4 inserts: the battery-end piece (Plate 3), 3 in the inner lap (the right one is optional: its screw can't go in, step 67)

Parts and hardware:

- Print: `side_right`
- 3 x M4 heat-set insert

### 13. M4 inserts: the fixed roller bracket (Plate 43), 5: 2 in its back face (top tie), 3 up into its feet from below

Parts and hardware:

- Print: `fixed_roller_bracket_v3`
- 5 x M4 heat-set insert

### 14. M4 inserts: the screw end tower (Plate 32), 2 up into its feet from below

Parts and hardware:

- Print: `screw_end_tower_v3`
- 2 x M4 heat-set insert

### 15. M4 inserts: the drum (Plate 18), 4 in the left flange, for the hub

Parts and hardware:

- Print: `drum_v4`
- 4 x M4 heat-set insert

### 16. M5 inserts: the fixed roller bracket (Plate 43), 2 in its top plate, from above, for the roller bolts

Parts and hardware:

- Print: `fixed_roller_bracket_v3`
- 2 x M5 heat-set insert

## 2. Bench: the battery-end piece

### 17. Battery-end piece: a captive M5 nut into the hex pocket under its floor (for the main fuse battery-end bolt)

The battery-end piece's inserts are already in (steps 4 and 12).

Parts and hardware:

- Print: `side_right`
- 1 x M5 nut

### 18. Main fuse: the Blue Sea 5191 MRBF block on its pad (the rails take its raised section), the 40 A MRBF fuse over the stud

The fuse block goes on its pad, then the 40 A fuse (Blue Sea 5176) drops over its stud. With pack B or the charger in, its bar is pack +, fuse or no fuse, and the stud only through the fuse: both stay out while any tool is on the block.

Parts and hardware:

- 1 x Blue Sea 5191 MRBF fuse block
- 1 x Blue Sea 5176 40 A fuse

### 19. Battery-end bolt: M5 x 14 socket head and fender washer, loose (the two ring terminals go under the washer when wiring)

The bar's hole is wide, so the M5 fender washer goes flat on the bar first, then the M5 x 14 socket screw, down into the nut under the floor. Leave it loose: two rings go between the washer and the screw's head later. That screw is pack + whenever pack B is plugged in, and its tip sits flush with the unit's underside: press a square of 2 mm foam over the nut's pocket and tape over it, two layers. Never set the unit on metal without that cover.

Parts and hardware:

- 1 x M5 fender washer
- 1 x M5 × 14 socket head

### 20. M8 nut on the fuse stud, loose until wiring (75 in-lb max)

Parts and hardware:

- 1 x M8 nut (comes with the fuse block)

### 21. WAGO bracket onto the bay wall, lowered from above (on the bench)

Use version 2 from Plate 16 (printed on its side): its shelf is 3 mm with a fillet at the root (the Plate 9 one is 1.5 mm and snaps there), and a pocket underneath clears the fuse stud. The WAGO sits on the shelf, its two cable ties through the slots.

Parts and hardware:

- Print: `wago_bracket_v2`

### 22. WAGO bracket screws: 2 × M3

Parts and hardware:

- 2 x M3 × 8 socket head

### 23. Fan duct and the Noctua fan, inside the battery-end piece's rear wall

From inside the battery-end piece, against its rear wall (the screws come in from the back next). The fan sits just over the fuse block's stud: in the model 1.0 mm from the stud and 1.9 mm over its nut, and your stud is about 6.5 mm taller. If it touches the stud or nut, leave the fan out of its bracket for now.

Parts and hardware:

- Print: `fan_duct_frame`
- 1 x Noctua NF-A4x10 5V fan

### 24. Fan screws: 4 × M3 × 25 countersunk from the back, through the rear wall and the duct

Parts and hardware:

- 4 x M3 × 25 flat head

## 3. Bench: the drum and its bearing holders

### 25. Drum: the left goBILDA hub, flat face on the left flange (its spigot toward the bearing)

Use drum version 4 from Plate 18: the rope goes in a slot from the flange's rim and lies in an open maze on its outer face, so nothing is threaded (the Ø12.4 bore as before). The Plate 1 drum's Ø12.1 bore does not go on the 12 mm shaft. First drill this hub's 4 threaded holes out to 3/16 in (4.76 mm) all the way through: the screws at step 26 must slide through the hub and thread only into the drum's inserts. Left threaded, a screw catches the hub's thread first and then has to find the insert's thread too: it binds before it's in and can't pull the hub tight. The bigger hole also leaves room for inserts that went in a little off. No Loctite 638 for the fit test (see step 29). The drum's inserts are already in (steps 5 and 15).

Parts and hardware:

- Print: `drum_v4`
- 1 x GoBILDA 1301 hub, 12 mm bore

### 26. Hub screws: 4 × M4 × 12 button head, through the hub (its holes drilled to 3/16 in) into the flange's inserts

Through the hub's 4 holes (drilled to 3/16 in at step 25) into the 4 M4 inserts you put in the flange during the insert prep. The head sits 8 mm from the flange (the hub), so each screw gets 4 mm of thread in its 5 mm insert, about 6 turns, and its tip stops 1 mm short of the insert's end. If a screw stops turning with its head still off the hub, the hub hole is still threaded or the insert went in crooked: back it out and check, rather than force it. Tighten evenly, firm but not hard (the inserts are in plastic). If they will not all line up: start each screw as far as it goes, then hold a hot iron on one screw head at a time. As soon as its insert softens, about 20 to 30 seconds by estimate, it moves to where the hub holds the screw: turn the screw in a little, take the iron away, and leave the screws in until the drum is cold. Go gently: the plastic round the insert softens too.

Parts and hardware:

- 4 x M4 × 12 button head

### 27. Rope into the maze: slide it into the slot at the flange's rim, lay it along the channel, its stopper knot in the pocket *(by hand)*

With drum version 4 there is nothing to thread: from inside the drum, slide the rope into the slot at the top of the left flange (it is open at the rim), lay it along the wavy channel on the outer face, tie a stopper knot (a double overhand) and seat it in the round pocket at the end. Press it into the channel all the way round.

![figure maze_1_rope](docs/fig/maze_1_rope.png)

*From inside the drum, slide the rope into the slot at the top of the left flange (it is open at the rim), press it into the wavy channel all the way round, tie a stopper knot (a double overhand) and seat it in the round pocket at the end.*

### 28. Maze plate onto the left flange over the rope (its gap over the hub's pinch screw): 6 x M3 x 10 countersunk

With drum version 4 this is the maze plate from Plate 18 (the Plate 6 ring is not used): flat side on the flange, over the rope in its channel, the gap in the C over the hub's pinch screw. 6 x M3 x 10 countersunk into the inserts, tightened evenly across.

![figure maze_2_plate](docs/fig/maze_2_plate.png)

*The maze plate goes on flat side down, over the rope, its gap over the hub's pinch screw (a 3 mm hex key goes straight in there). 6 x M3 x 10 countersunk, tightened evenly across.*

Parts and hardware:

- Print: `rope_maze_plate`
- 6 x M3 × 10 countersunk

### 29. Slide the 12 mm round shaft through the hub and both flanges

Tighten the hub's pinch screw through the gap in the maze plate (a 3 mm hex key goes straight in from the side). Skip the Loctite 638 for the fit test: the hub's pinch screw holds enough to turn it by hand and for the lowest motor force, and the hub comes off again. No 24 h wait. The Plate 8 drum should slide on by hand with a little play.

Parts and hardware:

- 1 x 12 mm round shaft, 200 mm

### 30. Both bearing holders (pillow blocks) on the bench: the inner steel cheek of each

Use version 2 of the holder and both cheeks, from Plate 18. Its bearing seat is Ø28.45 with a lead-in chamfer at each end (the Plate 1 holder's Ø28.2 is too tight for the 28 mm bearing), and the two cheek bolts sit level with the bearing's centre, one each side, so they clamp the cheeks evenly (they were 10 mm below it). The cheeks are PLA stand-ins (2 mm steel in the real build).

Parts and hardware:

- Print: `bearing_cheek_left_rear_v2` (printed stand-in for a 2 mm steel part)
- Print: `bearing_cheek_right_front_v2` (printed stand-in for a 2 mm steel part)

### 31. A 6001-2RS into each printed holder

Use the plain 6001-2RS (PGN), with no flange. The uxcell F6001-2RS look the same (12 × 28 × 8) but have a lip round one end of the outer ring: they are the exit pulleys (step 54) and won't go into the holder. Push it in square to the seat, pressed in with your thumbs: the chamfer leads it in. It should need a firm push and not fall out. If it still won't go, sand the seat lightly; never hammer it (the balls take the blow).

Parts and hardware:

- 2 x 6001-2RS bearing
- Print: `bearing_holder_left_v2`
- Print: `bearing_holder_right_v2`

### 32. The outer steel cheek on each

The version-2 PLA stand-ins from Plate 18.

Parts and hardware:

- Print: `bearing_cheek_left_front_v2` (printed stand-in for a 2 mm steel part)
- Print: `bearing_cheek_right_rear_v2` (printed stand-in for a 2 mm steel part)

### 33. Cheek bolts: 2 × M3 × 16 per holder, into the 2 nuts in a nut keeper

Press 2 M3 nuts into a nut keeper's hex pockets (Plate 18, one per holder) and hold it on the cheek on the nut side, pockets in: on the left holder that is the inner cheek (drum side), on the right the outer one (gear side). The bolts go in from the other side, level with the bearing's centre, and pull straight into the nuts: no spanner. Snug, evenly: the cheeks only hold the bearing in. On the right holder the heads face the drum, 0.76 mm from its flange: use button-head M3 × 16 there if you have them (socket heads are 3 mm tall).

Parts and hardware:

- 4 x M3 × 16 socket head
- 4 x M3 nut
- Print: `cheek_nut_keeper`

### 34. Slide both holders onto the shaft ends, Loctite 641 on the shaft under each inner ring

Skip the Loctite 641 for the fit test: slide the bearings on dry, so it all comes apart again.

### 35. 27T gear onto its hub: 4 × M4 × 16 button heads into 4 M4 nuts in the gear *(by hand)*

Use the gear from Plate 33: no inserts, no split clamp. First drill the hub's 4 threaded holes out to 3/16 in (4.76 mm), all the way through, as you did on the drum's other hub: left threaded, a bolt catches the hub's thread and cannot pull tight. Gear on the bench, pockets up: an M4 nut into each of its 4 pockets, tape across them. Turn the gear over, tape down, and set the hub on it, its flat face on the gear. 4 M4 x 16 button heads down through the hub into the nuts: start all 4, then snug them crosswise, about 1 N·m. Peel the tape off. If the old gear and hub are already in the unit: back off that hub's pinch screw and slide both off the right end of the shaft, taking the ODrive bracket off first if it is in the way. The same hub goes on the new gear.

Parts and hardware:

- Print: `drum_gear_27T`
- 1 x Your goBILDA hub, holes drilled to 3/16 in
- 4 x M4 × 16 button head (through the hub)
- 4 x M4 nut (in the gear)

### 36. The 27T gear and hub onto the right shaft end, and tighten the hub's pinch screw

Turn the drum by hand and check that nothing touches: the teeth start 2 mm past the nut keeper and the cheek bolts' ends.

It goes on after the right holder, hub outward, with the hub's end flush with the shaft end. Tighten the hub's pinch screw firmly: this gear only drives the level-wind, and its bore centres it on the shaft.

### 37. Coupling onto the left shaft end (on the bench: the motor face plate is already on the frame)

Yours is the uxcell 10 to 12 mm aluminium coupling, standing in for the steel one shown. It has no torque rating and slips somewhere around 30-50 lb: fine for light tests.

Parts and hardware:

- 1 x Uxcell 10 to 12 mm coupling

## 4. Bench: the 15T gear

### 38. 15T gear onto its Sonic Hub: 4 × M4 × 16 button heads into 4 M4 nuts in the gear *(by hand)*

Use the gear from Plate 33 on your Sonic Hub, the same way: drill the hub's 4 holes to 3/16 in, nuts in the pockets, tape, gear tape-side down, 4 M4 x 16 button heads down through the hub, snug crosswise at about 1 N·m, tape off. Leave the hub's pinch screws loose until the level-wind is timed.

The gear for the screw, on its Sonic Hub. The bolts come in from the hub side, and the nuts sit in the gear.

Parts and hardware:

- Print: `screw_gear_15T`
- 1 x Your goBILDA hub, holes drilled to 3/16 in
- 4 x M4 × 16 button head (through the hub)
- 4 x M4 nut (in the gear)

## 5. Bench: the fixed roller bracket

### 39. Fixed roller bracket, the Plate 43 square frame with its rope guides (all its inserts are in, the 3 in its feet too): its rollers, 2 × 626ZZ in each pocket

Use the Plate 43 square frame: version 2 with a rope guide, a small "volcano", above and below the rope between the 2 roller stacks. Its inserts, pockets and feet are as version 2. The fixed roller bracket's inserts are already in (steps 6, 13 and 16).

Each pair rests on the 0.9 mm boss on the lower plate (inner ring only), so the outer rings run clear of the plate.

Parts and hardware:

- Print: `fixed_roller_bracket_v3`
- 4 x 626ZZ bearing

### 40. Fixed-roller shoulder bolts (6 × 16) up from under the foot through the access bores, into the top-plate inserts

Parts and hardware:

- 2 x Shoulder bolt 6 × 16, M5

## 6. Bench: the covers, with the screen and Pi

### 41. Right cover: the battery front pad, 2 mm adhesive EVA inside its front wall, over the packs' end faces

Use the version-2 cover from Plate 12: the grille over the ODrive has vertical slots now, so it prints without supports. The right cover's inserts are already in (step 8).

Parts and hardware:

- Print: `cover_right_v2`
- Print: `battery_front_pad`

### 42. Left cover: the screen into its front window, from behind, its glass flush with the front

Use the version-2 cover from Plate 11: the window is open at the bottom (the old one left a 0.1 mm strip that snapped) and the vent ribs are 3.5 mm (were 2.5). There is no bezel: hold the glass flush in the window with the cover lying on its front, and the 2 mounts hold it from behind. The left cover's inserts are already in (step 7).

Parts and hardware:

- Print: `cover_left_v2`
- 1 x Waveshare 4 in HDMI LCD (C)

### 43. Screen mounts: 2 prints onto the screen's 4 spacers, 4 × M2.5 × 6 socket head from behind

Use the 2 mounts from Plate 32 in place of the screen frame, with your M3 inserts in their legs. Each takes 2 of the screen's spacers. The holes have 0.45 mm of room either way, so leave the 4 M2.5 screws loose until the M3 screws are in, then tighten them. Check first that an M2.5 screw turns into a spacer by hand: M2.5 is the Raspberry Pi's thread, and the maker does not state it. M2.5 x 6 goes about 3 mm into the spacer. The screen frame's inserts are already in (step 9).

Parts and hardware:

- Print: `screen_mount_left`, `screen_mount_right`
- 4 x M2.5 × 6 socket head

### 44. Screen mount screws: 2 × M3 × 8 flat head from the front of the cover, into the inserts in their legs

Through the 2 holes already in your cover, into the inserts in the mounts' legs. The legs stand on the inside of the front wall, so the screen cannot come forward. Your cover does not need reprinting. Keep wires off the 2 mounts when you route them.

Parts and hardware:

- 2 x M3 × 8 flat head

### 45. Raspberry Pi up to the ceiling bosses

Parts and hardware:

- 1 x Raspberry Pi 4

### 46. Pi screws: M2.5 from below through the board

Parts and hardware:

- 1 x M2.5 × 6 socket head
- 3 x M2.5 × 5 socket head

## 7. Bench: the exit swivel

### 47. Exit bearing housing: the first swivel bearing (16008-2RS) in from the front

Use version 3 from Plate 22: its two 16008 seats are Ø68.8 with a 0.8 mm lead-in, so the bearings slide in by hand. Version 2 (Plate 20, Ø68.45) was still too tight, and the Plate 7 housing (Ø68.0) has no room at all. To use the version-2 housing anyway, sand its seat evenly all round until a bearing slides in. Push each bearing in square: the first stops on the lip at the back of the housing, the second against the first.

Parts and hardware:

- Print: `exit_bearing_housing_v3`
- 1 x 16008-2RS bearing

### 48. …then the second

Parts and hardware:

- 1 x 16008-2RS bearing

### 49. Front outer-race retainer onto the housing, and its 4 × M3 × 40 flat heads through it and the housing (tightened at step 168)

Use version 3 from Plate 21: 4 mm thick (the Plate 7 one is 1.2 mm, and its screw countersinks went deeper than the plate). Flat side on the housing and the front bearing's outer ring, countersinks out; the chamfer round its bore faces out too (it clears the pulley flanges as the swivel turns). Line its 4 countersunk holes up with the housing's and drop the 4 × M3 × 40 flat heads through both now, while the front is open: they sit flush in the countersinks, hold the retainer on (no tape), and stick out 9.3 mm behind the housing. Set the swivel down on its front or its side from here on, so they don't slide back. Nothing to tighten yet: at step 167 their tips go through the cover's wall, and at step 168 they screw into the inserts in the fixed roller bracket's front face.

Parts and hardware:

- Print: `exit_front_retainer_v3`
- 4 x M3 × 40 flat head

### 50. Exit carrier (version 6) into the housing, bare: its hub through both 16008 bearings, from the front

Use version 6, printed from `exit_carrier_v6`, front face down: the V-grooves for the side pins and the cross-shaft slots open downward under 45° roofs, and the 4 nut pockets at the back of its side plates open upward. Its hub is version 3's (the hub screws come in from its front face, their nuts sit in the rear disc) and the pulley axle holes are Ø12.45 as before. Nothing goes into it on the bench: its 4 clamp-bar nuts go in after the pulley axles. The carrier goes in bare, from the front: the hub screws come in from its front face next, and pulley B would cover one of them. Its round hub (Ø39.9) passes through the front retainer's opening and both bearings' inner rings until the shoulder at the base of the hub stops on the front bearing. The hub's back end is then level with the rear bearing, where the rear disc goes next. Any turn of the carrier will do: it swivels. The housing is drawn see-through here so you can see the hub go in. If the hub is tight in the bearings (their bore is 40 mm), sand the hub lightly rather than force it. The pulleys and axles, then the square of metal shafts and its clamp bars, go on after the hub screws.

Parts and hardware:

- Print: `exit_carrier_v6`

### 51. Rear inner-race retainer (version 4) on the hub's back end, nut pockets out

Use version 4 from Plate 26: 5 mm like version 3, but instead of its 3 counterbores it has 3 hex pockets in its back face for the hub nuts (2.2 mm of disc under each nut). Flat side on the hub's back end and the bearing's inner ring, nut pockets out.

Parts and hardware:

- Print: `exit_rear_retainer_v4`

### 52. Hub nuts: press 3 M3 nuts into the pockets in the rear disc's back face

With the version-4 rear disc (Plate 26) the 3 nuts sit in hex pockets in the disc's back face, where you can see them: press each one in with a fingertip (a snug fit; it ends 0.4 mm under the face). Do it with the disc on the hub, through the housing's rear opening, or on the bench before the disc goes on, pockets out. The carrier's hub (version 6, as version 3) has no nut holes.

Parts and hardware:

- 3 x M3 nut

### 53. Hub screws: 3 × M3 × 20 flat head from the front, sunk in the hub, through the disc into the 3 nuts (2 mm hex key)

3 × M3 × 20 flat head from the front, while nothing is in front of the hub yet: each goes into its recess in the hub's front face (Ø6.45, 4 mm deep), through the hub and the disc, into the nut in the disc's back face. A 2 mm hex key: screw 3 (the bottom one, between the cheeks) straight in down the rope slot; screws 1 and 2 (beside the cheeks) with an L-key, short arm in the head, long arm out to the side. Hold each nut with a fingertip from behind until it bites, so the screw does not push it out of its pocket. Tight, the heads sit 4.3 mm inside the hub, and each tip comes 0.7 mm through its nut and stays 1.1 mm clear of the fixed rollers behind the housing. The swivel is drawn see-through here. (Version-2 carrier with the version-3 disc: M3 × 16 socket heads from the back into the nuts inside the hub.)

Parts and hardware:

- 3 x M3 × 20 flat head

### 54. Exit pulleys, now the hub joint is done: 2 × F6001-2RS flanged bearings, flanges on opposite sides (the rope runs on the outer rings)

Parts and hardware:

- 2 x F6001-2RS flanged bearing (exit pulley)

### 55. Pulley axles: 2 × ISO 7379 12 × 25 shoulder bolts (M10) through both cheeks and the pulleys

Parts and hardware:

- 2 x Shoulder bolt 12 × 25, M10

### 56. Axle nuts, on the far side of each: 2 M12 washers over the shoulder, an M10 washer and the M10 nyloc, snug

The 12 × 25 shoulder ends inside the M12 washers, so the nut squeezes the inner rings of the pulleys through the printed bosses (snug only). If it bottoms first, add a third M12 washer.

Parts and hardware:

- 4 x M12 washer, 24 mm OD
- 2 x M10 washer
- 2 x M10 nyloc nut

### 57. Clamp-bar nuts: 4 M3 nuts into the pockets at the back of the side plates, slid in from the outside

Now the axle stack is on: 4 M3 nuts into the hex pockets at the back of the carrier's side plates, 2 per side. Slide each one in flat from the outside, behind the side plate, and drop it into its pocket (tweezers help). The right-hand two go in only now: seated earlier they would block the M12 washers going onto the axles, and they just clear the M10 washers. The lower corner of each right-hand pocket is open toward the axle (the washers' way on): the nut still sits on the pocket's floor and walls.

Parts and hardware:

- 4 x M3 nut

### 58. Two 5 × 40 stainless cross shafts into the slots above and below the window

Two 5 × 40 stainless dowel pins (to buy), from the front: each drops into the V at the back of its slot, its ends closed in (0.2 mm end play). They sit behind the side pins, and the pins and the clamp bars' pads hold them in. A rope pulled nearly straight up or down brushes them; everything else runs off the pins and the pulleys.

Parts and hardware:

- 2 x Pin 5 × 40, stainless (cross shaft)

### 59. Two 5 × 70 stainless pins into the V-grooves in the side plates, in front of the cross shafts

Now two 5 × 70 stainless dowel pins (to buy: the 5 × 60s are 10 mm too short). Each lies in the V-groove in the face of a side plate, in front of the two cross shafts' ends (0.13 mm apart where they cross), its ends standing 1.7 mm past the clamp bar. Hold them in until the bars are on. The rope touches only these 4 shafts and the pulleys.

Parts and hardware:

- 2 x Pin 5 × 70, stainless (side pin)

### 60. Two printed clamp bars (version 6), their inner edges against the pins

Now the two clamp bars of exit version 6, printed from `exit_clamp_bar_left_v6` and `exit_clamp_bar_right_v6`, front face down. Each is a plain bar: its inner edge (a 0.65 mm flat, then 45°) presses its pin back into its V-groove, and the two pads on its back press the cross shafts' ends into their slots. Lay each on, the 45° edge against the pin, the pads over the cross shafts. Its face is 0.42 mm behind a rope pulled straight out sideways, so the rope never reaches it.

Parts and hardware:

- Print: `exit_clamp_bar_left_v6`
- Print: `exit_clamp_bar_right_v6`

### 61. Clamp-bar screws: 4 × M3 × 10 flat head, flush in the bars

4 × M3 × 10 flat head, 2 per bar, a 2 mm hex key straight in from the front, into the nuts at the back of the side plates (step 57). Snug them evenly and stop: the bars clamp the pins and the cross shafts and stand 0.2 mm off the carrier's face, so don't pull them down flat. The heads sit 0.1 mm under the bars' faces and each tip comes 1.8 mm through its nut. Nothing on the carrier takes a brass insert: it uses nuts throughout.

Parts and hardware:

- 4 x M3 × 10 flat head

## 8. The frame and the end pieces

### 62. Frame down, then the motor-end piece (floor, rear wall, handle loop, rear housing) against it

The frame is one print (Plate 1), with heat-set inserts where a metal frame would be tapped. Fit test only: turn things by hand and run the motor at the lowest force. The frame's inserts are already in (step 3), and the motor-end piece's (step 1).

Parts and hardware:

- Print: `frame`
- Print: `side_left`

### 63. Housing land: 6 × M4 countersunk (two columns X -5.5 / 22) through the land and the rear plate, washer and nyloc nut inside

The heads sit flush in the land.

Parts and hardware:

- 6 x M4 × 25 flat head
- 6 x M4 washer
- 6 x M4 nyloc nut

### 64. Link pins: 2 x 3 x 18 pressed through the housing land into the blind reamed holes in the rear plate (X -15)

The rear wall is printed: press the pins in gently. If a hole is too tight, open it with a 3 mm drill rather than forcing it.

V0 as built: Only for the earlier spring-latch rack mount (steps 175-184 in the notes). With the 10 lb test mount these pins are not needed.

Parts and hardware:

- 2 x Dowel pin 3 × 18

### 65. Latch pins: the two 4 x 16 slider guides and the 8 x 16 anvil, pressed through the rear plate from inside (flush with its inner face)

The rear wall is printed: press gently, and open a tight hole with a 4 or 8 mm drill rather than forcing it.

V0 as built: Only for the earlier spring-latch rack mount. With the 10 lb test mount these pins are not needed.

Parts and hardware:

- 2 x Dowel pin 4 × 16
- 1 x Dowel pin 8 × 16

### 66. Battery-end piece (floor, step wall, bay wall, saddles, main fuse, WAGO bracket) in from the right, against the frame

The step wall and the floor under the bay are part of this piece; its lap strip slides along the inside of the rear wall.

### 67. Battery-end lap: 3 × M4 countersunk through the outer top land and the rear plate into the inner lap's inserts

Use two screws, the left and middle ones. Leave the right one out: this piece's step wall overhangs its head by 2 mm, so it can't go in. The left two are 7.5 mm apart with 8 mm heads: put the left one in first, and if the middle head touches it, file a little off its edge. (The main build drops to the two bolts that fit,.)

Parts and hardware:

- 2 x M4 × 18 flat head
- 1 x M4 × 20 flat head

### 68. Drop 1 M3 nut into the tab pocket on the left end piece

There is only this 1 nut, and it is M3. It goes in the hex pocket on top of the left end piece's front tab, open at the top, 2.6 mm deep. The nut is 2.4 thick, so it sits just under the top of the tab.

Parts and hardware:

- 1 x M3 nut

### 69. Bolt the left end piece down from below: 1 M3 × 16 flat head

It comes up from under the frame, through the frame and the tab, into the nut from the step before. There is only this 1 screw.

Parts and hardware:

- 1 x M3 × 16 flat head

### 70. MRBF pad: 2 x M3 socket head down through its bosses into the tapped base plate (printed: the inserts)

Parts and hardware:

- 2 x M3 × 10 socket head

## 9. The rail and the traveller

### 71. MGN15 rail (200 mm) straight on the plate

Parts and hardware:

- 1 x MGN15 rail, 200 mm

### 72. Rail screws: 3 × M3 down into the inserts

Parts and hardware:

- 3 x M3 × 10 socket head

### 73. Left holder (Plate 44): drill its 2 holes through the base, with the template on the rail's left end, then countersink them from below *(by hand)*

Do this now, while the base is still open: the template indexes on the rail. Print the template (L3b) with the holder, on Plate 44. Turn it so its countersunk guides face up, slot it over the rail's left end and push it right until it stops against the rail's end face, then hold it flat on the base. Drill both guides straight down through the base, 3.4 mm (3.5 is fine). The holes come out 8.5 mm left of the rail's end face, 2.5 mm in front of the rail and 2.3 mm behind it. Take the template off. From below, countersink both holes until an M3 flat head sits flush: an 8 mm bit turned by hand. If your kit has no flat heads, counterbore them 6 mm across and 3.3 mm deep instead, for M3 × 12 socket heads.

![figure plate44_drill](docs/fig/plate44_drill.png)

*The template on the rail's left end (left), and the 2 holes from above, front at the bottom (right).*

Parts and hardware:

- Print: `tools/tool_drill_template_L3b`
- Tool: 3.4 mm drill bit (3.5 is fine)
- Tool: 8 mm drill bit, turned by hand, to countersink

### 74. MGN15H carriage onto the rail from its end

Keep the plastic retainer in the carriage until it is on the rail, or the balls fall out.

Parts and hardware:

- 2 x MGN15H carriage

### 75. Printed traveller frame onto the carriage

Use the Plate 43 frame: version 3 (Plate 18) with a rope guide, a small "volcano", above and below the rope between its 2 rollers, and the rope groove under them filled. The rest is version 3: the edge closed with a 1 mm ear over each hole, and no M5 inserts: the roller bolts thread straight into the plastic (step 78).

Parts and hardware:

- Print: `traveller_frame_v4`

### 76. Carriage screws: 4 × M3 × 8 (hex key through the access holes; the rollers are not in yet)

The back two screws can't pass the top plate's small key holes: slip them in from behind through the gap where the rollers go, then turn them with the hex key through those holes. If the screws look too short, the head is not down in its counterbore: seated, each one reaches 6 mm into the block. All 4 counterbores are tight. The back two have only 0.13 mm a side, so turn a 6 mm drill through them by hand. The front two are 0.30 mm short on the outer wall side, and that wall is only about 1 mm thick, so shave that side with a knife instead of drilling. Do not swap to longer screws: an M3 x 8 seated reaches the rail's top, so anything longer can drag on it.

Parts and hardware:

- 4 x M3 × 8 socket head

### 77. Travelling rollers: 2 × 626ZZ each, between the frame plates

Each pair rests on the 0.9 mm boss on the bottom plate (inner ring only), so the outer rings run clear of the plate.

Parts and hardware:

- 4 x 626ZZ bearing

### 78. Roller shoulder bolts (6 × 16) down from the top, heads sunk

Version 3 has no inserts here: run an M5 tap down each Ø4.2 hole first (or drive the bolt in slowly and square), then snug the bolt. Its shoulder carries the roller, so it only needs to be snug. A version-2 frame takes them in its M5 inserts. If the shoulder will not pass the top hole: that hole is drawn 6.45 but it is only 2 mm long and printed over the roller gap, so its underside droops in. Turn a 1/4 in (6.35) drill through it by hand, from the top, or scrape it with a knife, until the bolt drops through freely. Only the top hole: the 4.2 hole in the bottom plate is what the thread bites into, so do not open it. Blow the chips out, and if the rollers are in, stop as soon as the drill is through the plate.

Parts and hardware:

- 2 x Shoulder bolt 6 × 16, M5

### 79. T8 brass flange nut into the frame nut block

Parts and hardware:

- 1 x T8 brass flange nut

### 80. Nut flange screws: 4 × M3 × 10 low head

Parts and hardware:

- 4 x M3 × 10 button head

## 10. The drum goes in

### 81. An M4 nut into the hex pocket on top of each of the 8 holder feet

The last thing before the drum module goes in: 4 per holder. They sit loose in their pockets until the screws come up from below (step 83), so lower the module level. If a pocket lets its nut drop out, a scrap of tape over it holds it.

Parts and hardware:

- 8 x M4 nut

### 82. Lower the drum module onto the base

The holder feet sit over their 8 holes in the base.

### 83. Holder feet: 8 x M4 countersunk up through the base plate into the captive nuts (from below)

Heads flush with the underside; the pockets stop the nuts turning.

Parts and hardware:

- 8 x M4 × 14 flat head

## 11. The board plate

### 84. Front board plate (its 12 inserts are already in)

Use front_board_plate_v3. Its inserts are already in (steps 2 and 10). V0's final board plate is front_board_plate_v3: the standoffs are built in as 10 bosses, and the 10 loose printed standoffs are not used.

Parts and hardware:

- Print: `front_board_plate_v3`

### 85. Board plate foot: 2 × M3 × 8 from below

2 x M3 x 8 socket head up through the floor into the 2 inserts in its foot.

Parts and hardware:

- 2 x M3 × 8 socket head

## 12. The motor

### 86. Motor spacers (3 mm) against the plate

Parts and hardware:

- 4 x Motor spacer 5 × 10 × 3 mm

### 87. Motor in from the left, shaft into the coupling

Your APS 8072S.

Parts and hardware:

- APS 8072S motor

### 88. Motor screws: 4 × M5 × 14 through the plate and spacers

Yours: to keep the 4 loose spacers lined up: put all 4 screws through the plate first, so their tips stick out behind it, and slide a spacer onto each tip, with a wrap of masking tape behind it if it falls off. Then bring the motor up onto the tips and start each screw a few turns before tightening any. Your motor face is 56 mm, measured. Use the frame's 4 diagonal holes, the 56 mm set, with the leads at the top. Ignore the 4 straight up, down, left and right holes, the 59 mm set: they are wrong for your motor. If a hole binds, open it with a 5.5 mm drill. M5 x 14 threads in about 4.6 mm and M5 x 16 about 6.6, which is better. Nothing longer: your limit is 8 before the wires and coils.

Then tighten the coupling clamps.

Parts and hardware:

- 4 x M5 × 14 socket head

## 13. The ODrive

### 89. Glue the encoder magnet into the right shaft end

Done here, just before the ODrive goes in (the last time the shaft end is reachable), so it cannot pick up steel bits or be knocked off while you build. Glue: clear RTV silicone (not epoxy or super glue). The steel shaft pulls the magnet on anyway; the silicone keeps it from sliding off centre. A small dab on the shaft end, the centring cap from Plate 18 over the gear hub's round boss (a smear of petroleum jelly in its hole), the magnet into the hole; leave the cap on about a day (it skins in an hour, cures in about 24 h), then pull it off. In the model the magnet stands 1.5 mm off the shaft (1 mm from the ODrive's sensor); glued straight on, it is about 2.5 mm away: if the encoder reads poorly when you set the ODrive up, add a 1.5 mm spacer under it.

Parts and hardware:

- 1 x 6 × 5 mm diametric magnet
- clear RTV silicone

### 90. ODrive bracket (an M3 nut into the pocket on top of the rear foot first; the front foot has an insert)

Use odrive_bracket_v6. Its 3 keys drop into the base slots, so it fits one way only and tightening can't drag it. Drop the M3 nut into the rear foot's pocket before the bracket goes on. Before the ODrive goes on, check the magnet gap: lay a steel rule flat on the magnet's end across one post's face; a 1.5 mm hex key must slide between the rule and the post face, a 3 mm one must not (a 1.2-2.7 mm gap to the chip).

Parts and hardware:

- Print: `odrive_bracket_v6`
- 1 x M3 nut

### 91. Bracket feet: 2 × M3 countersunk up through the plate, one into the nut on top of a foot, one into the other foot's insert

Front foot: M3 x 14 flat head up through the base into the insert. Rear foot: M3 x 12 flat head up into the nut.

Parts and hardware:

- 1 x M3 × 14 flat head
- 1 x M3 × 12 flat head

### 92. ODrive Pro with its heat spreader and terminal block

Parts and hardware:

- ODrive Pro, heat spreader and terminal block

### 93. Spreader to the bracket: 4 × M4 × 12, nuts in the pockets

Easier on the bench: bolt the ODrive's spreader to its bracket before the bracket goes on the base. 4 x M4 x 12 socket heads into the 4 M4 nuts in the posts. Then turn the drum slowly by hand through one turn: nothing should tick.

Parts and hardware:

- 4 x M4 × 12 socket head
- 4 x M4 nut

### 94. WAGO 221-615 lever nut into the bracket

It stands upright on the bracket's shelf with its levers facing out. Stick it to the bracket with a strip of your 3M VHB 5925, so the levers stay free to open while you wire. The 2 slots in the shelf take cable ties: the ties run over the lever side and would hold the levers shut, so only add them once every wire is in.

Parts and hardware:

- 1 x WAGO 221-615 lever nut

## 14. The level-wind

### 95. Screw-end tower (the inserts in its feet are in)

The screw end tower's inserts are already in (step 14).

Parts and hardware:

- Print: `screw_end_tower_v3`

### 96. Tower screws: 4 × M4 countersunk up through the base plate (the end two into the foot inserts, the flange two with washers and nuts on top), 1 × M3 up through the plate, the rail's end hole and the foot, washer and nut on top

Parts and hardware:

- 2 x M4 × 18 flat head
- 2 x M4 × 14 flat head
- 1 x M3 × 30 flat head
- 2 x M4 washer
- 1 x M3 washer
- 2 x M4 nut
- 1 x M3 nut

### 97. MR128ZZ into the tower wall (a press fit on its crush ribs)

Fit test: use the version-3 tower from Plate 32. Press the bearing in from the left until it stops on the lip, by hand or with a socket on its outer ring, no Loctite. 3 small ribs in the seat crush as it goes in, so it sits tight and centred however the hole prints. It ends up about 1.4 mm in from the left face (the 0.66 above is an old number).

Parts and hardware:

- 1 x MR128ZZ bearing

### 98. Lower the 15T gear in, 8 mm left of the drum gear

### 99. Slide the 15T 8 mm right, into mesh with the drum 27T

Hold it there until the screw is through.

Parts and hardware:

- Super Lube grease

### 100. Printed thrust ring (Plate 33) between the 15T's hub and the tower, Super Lube on both faces

The 4 bolt heads on the end of the hub stand 0.5 mm into where a real thrust bearing's rim would be, so V0 uses a printed ring, 14.6 mm across, that sits between them. Grease on both its faces. The other thrust bearing, past the tower, stays.

Parts and hardware:

- Print: `screw_thrust_ring`

### 101. Gear tie: an MR128ZZ into it, then drop it over the top of the right bearing holder, beside the 15T

This holds the drum and the lead screw at the right distance when the printed frame flexes: 2 mm of flex is more than the teeth can take. Print it from Plate 32. It uses no screws. Press a spare MR128ZZ in from the left until it stops on the lip. Then lower the tie over the holder: its cap sits on the holder and its 2 cheeks, with its plate against their front edge and its stop behind the rear edge, and its plate lies just left of the 15T. The lead screw goes through its bearing next, and that keeps it from lifting. If the cap is tight, sand its inside: it has 0.3 mm of room over the 53 mm. Fit test only.

Parts and hardware:

- Print: `gear_tie`
- 1 x MR128ZZ bearing

### 102. Lead screw in from the right: tower, thrust ring, 15T, the gear tie, then the T8 nut (its left end stays free: the left holder goes on next)

It now goes through the gear tie as well: tower, thrust ring, 15T, tie, then the T8 nut. Press the bearing holder forward by hand, about 2 mm, so the tie lines up with the screw as its tip comes through. The gear's bore is 8.5 mm and the hub's is 8, so the screw should pass with the hub's pinch screws loose. If it drags, file any burr off the end of the screw. Do not force it.

Turn it through the nut. Tr8 × 2, 200 mm, used uncut. Its left end stays free for now: the left holder goes on over it next.

Parts and hardware:

- 1 x Tr8 × 2 lead screw, 200 mm
- Super Lube grease

### 103. Left holder (Plate 44) on the bench: file a flat on its round boss, press the MR128ZZ into its seat, then drop an M3 nut into each foot pocket *(by hand)*

The holder replaces the far-end screw stand, and the Plate 43 left tie is not used. First file a flat on the front (screen side) of its round boss: from the holder's left end to 2 mm short of the bearing seat, level with the flat front face under the boss. That is at most 2 mm off, in the middle. When the left cover goes on, straight down, the screw boss on the back of its screen mount passes there, and without the flat it hits the holder. Then press the MR128ZZ into the holder's seat from its open right side until it stops on the lip: by hand, or with a socket on its outer ring, no Loctite. 3 small ribs in the seat crush as it goes in, so it sits tight and centred. Then drop an M3 nut into each of the 2 hex pockets in its feet, from above. The stand's 688ZZ is a spare now.

![figure plate44_flat](docs/fig/plate44_flat.png)

*File the red part off: a flat on the round boss, level with the flat face under it, from the holder's left end to 2 mm short of the bearing seat. 2.2 mm at the most.*

![figure plate44_holder](docs/fig/plate44_holder.png)

*The holder from the front left, with its 2 nut pockets in the feet, and from the back right: the seat, open to the right.*

Parts and hardware:

- 1 x MR128ZZ bearing
- 2 x M3 nut

### 104. Left holder (Plate 44): lower it in just left of its place, slide it right (its arch over the rail's end, the bearing onto the screw's end), then 2 × M3 × 16 flat heads up from under the base into its nuts

With its flat filed and its bearing and nuts in, lower the holder in about 5 mm left of its place, then slide it right: the arch goes over the rail's end and the bearing onto the screw's last 3.5 mm. Stop when its 2 foot holes sit over the 2 holes you drilled with the template. Then 2 M3 × 16 flat heads up from under the base, through the holes into the nuts, and snug them. The rail's first hole, where the stand's long screw went, stays empty: the holder's bridge sits 0.1 mm over the rail's end and keeps it down. With socket heads: M3 × 12 in the counterbores. Turn the screw by hand: it should spin freely.

It holds the free end of the lead screw in its MR128ZZ, arches over the rail's end without bolting through it, and is the carriage's left stop. The traveller goes 25.6 mm further left than with the old far-end stand.

![figure plate44_in_place](docs/fig/plate44_in_place.png)

*The holder in place, covers off: the MR128ZZ on the screw's end, the 2 screws up from under the base, the traveller at its new left stop.*

Parts and hardware:

- Print: `left_screw_end_holder_L1b`
- 2 x M3 × 16 flat head

### 105. Outer F8-16M and the 8 mm collar: push the collar against it and tighten the set screw

Parts and hardware:

- 1 x F8-16M thrust bearing
- 1 x 8 mm shaft collar

### 106. Time the level-wind *(by hand)*

Wind the 3 dead wraps by hand, side by side, ending one wrap before the start of the track; the rope's lead from the anchor crosses the bare barrel behind them. Slide the traveller (turn the screw) until its rollers sit on the rope leaving the bottom of the drum at the start of the track. Clamp the 15T to the screw with the traveller there: from then on the gears keep it in step.

### 107. Clamp the 15T's hub on the screw: its 2 pinch screws *(by hand)*

Tighten the hub's 2 pinch screws with the traveller in time (above). The hub drives the gear and holds the screw against the thrust ring and bearing: enough for a fit test, not for real weight.

## 15. The fixed roller bracket and the top tie

### 108. Bracket down onto the front edge of the plate, in front of the carriage

### 109. Bracket foot screws: 3 × M4 countersunk up through the plate into the inserts in its feet

Parts and hardware:

- 3 x M4 × 16 flat head

### 110. Top tie over the traveller and the drum

Keep the top tie: it carries the pull on the fixed roller bracket back to the rear wall.

Parts and hardware:

- Print: `top_tie`

### 111. Tie screws: 2 × M4 down into the bracket inserts

Ball-end hex key from above.

Parts and hardware:

- 2 x M4 × 10 socket head

### 112. Tie rear screws: 2 × M4 countersunk from the back, flush in the rear plate, through it and the tie, nuts on the tie

The tie carries the exit's pull to the rear wall, so these are through bolts with nuts, not inserts. The heads seat flush in the rear wall.

Parts and hardware:

- 2 x M4 × 18 flat head
- 2 x M4 washer
- 2 x M4 nut

## 16. Soldering: the Teensy, CAN and regulator boards, and the motor leads

### 113. Soldering: the Teensy 4.0, solder the round-pin headers (leave the VIN-VUSB trace alone) *(by hand)*

Two jobs now: solder the round-pin headers onto the Teensy, and solder the female strips into its perfboard. The Teensy then plugs in, and can come out again. Leave the VIN-VUSB trace alone: the Teensy stays powered by its USB cable from the Pi, so it never needs cutting. SOLDERING TOOLS: an iron you can set in degrees; chisel tips about 2.4 mm (small wires) and 3.2 mm or wider (10 AWG), from the iron's own series: check its manual (900M-series irons: 900M-T-2.4D and 900M-T-3.2D); 63/37 rosin-core solder about 0.8 mm; no-clean rosin flux, never plumber's flux; brass wool; a third hand or clamp; heat-shrink; safety glasses; a fan or open window. A GOOD JOINT (in the picture): about 350 °C for leaded solder, 380 °C for lead-free (usual starting points, not measured by us). Wipe the tip, melt a little solder on it until it's shiny. Heat-shrink on first, well back. Fresh copper, 1/4 in, twisted, with flux; an old tinned end that won't take solder: cut it off, strip fresh. A dab of solder on the tip, its side under the wire 1 to 2 s, then feed the wire, not the tip. Tin both, lay them side by side, heat until it runs together, hold still 3 s. Good: smooth, strands show, survives a tug. A ball on top: flux, and reheat. Find any loose solder balls before you plug anything in.

V0 as built: The Teensy 4.0 died on November 26 (3.3 V shorted to ground, cause unknown) after working loose on its pin sockets. For the last tests an ESP32-S3 development board on a perfboard took its place: see WIRING.md.

![figure w_solder_joint](docs/fig/w_solder_joint.svg)

*A good solder joint: the same for every one in this build.*

![figure w_wire_list](docs/fig/w_wire_list.svg)

*Every wire, on one page: gauge, colour and cut length. Tap it and zoom in.*

![figure w_teensy_pins](docs/fig/w_teensy_pins.svg)

*The Teensy's edge pins. Coloured pins are the ones this build uses.*

![figure w_teensy_headers](docs/fig/w_teensy_headers.svg)

*Solder the male pins to the Teensy. The strips and the perfboard hold them square.*

![figure w_teensy_strips](docs/fig/w_teensy_strips.svg)

*Solder the strips into the perfboard, and drill its 2 holes.*

Parts and hardware:

- 1 x Teensy 4.0 on its perfboard
- Chanzon round-pin headers

### 114. Soldering: the CAN board, 4 wires to the Teensy's socket *(by hand)*

Four wires from the CAN board's 4 pins to the Teensy's perfboard. The board runs on 3.3 V from the Teensy. Printed on the board, in order: 3.3V, GND, CAN RX, CAN TX.

![figure w_can_board](docs/fig/w_can_board.svg)

*The CAN board, every pin. Read your own board too.*

![figure w_can_wires](docs/fig/w_can_wires.svg)

*The 4 wires. Underside joints first, then the CAN board's pins.*

Parts and hardware:

- 1 x Waveshare SN65HVD230 CAN board
- Teensy to the CAN board: 4 × 26 AWG, about 25 mm (cut 60 mm each, soldered at both ends)

### 115. Soldering: the ground row, and pin 2 to ground (no stop switch, no button) *(by hand)*

On the Teensy's perfboard. Solder bare wire from the left row's ground joint up into the empty top row and along it, at every hole: that is the ground row. Then black 26 AWG, 1 in, an eighth of an inch stripped off each end: one end on pin 2, the other on the ground row. The controller needs pin 2 tied to ground. There is no stop switch: pack B's plug is your off. There is no reference button either: the zero comes from reeling the cable in until the knot and carabiner stop at the exit. If you have already soldered the blue pin 3 wire and the black button wire, strip a quarter inch off each free end, tape them apart and tie them clear. Nothing else connects to them.

![figure w_pin2](docs/fig/w_pin2.svg)

*The ground row, and pin 2 tied to it.*

### 116. Soldering: the 5 V regulator board (Pololu D42V55F5) and its 8 leads *(by hand)*

Make it now, with the other boards; its power comes later (step 159). Solder the regulator onto its perfboard and wire its 8 leads, in the pictures below. The Teensy's red lead goes on the 5 V run and its other end is taped: it stays off the Teensy's 5V pin for good, because the Teensy runs from its USB cable. The Teensy's black lead goes on the ground run, and its other end on the Teensy board's ground row. The ground link goes on the ground run too: it is the only ground link. Tape every free end. Crimp the ends while the crimper is out.

![figure w_reg_pins](docs/fig/w_reg_pins.svg)

*The regulator, every pin.*

![figure w_reg_perf](docs/fig/w_reg_perf.svg)

*The regulator on its perfboard, with its 8 leads.*

![figure w_crimp](docs/fig/w_crimp.svg)

*Crimp the ends, while the crimper is out.*

Parts and hardware:

- 1 x Pololu D42V55F5 5 V regulator

### 117. The controller, CAN and regulator perfboards onto the board plate's bosses

All three boards now. With the motor already on, take the board plate out first, by its 2 foot screws: the motor blocks them. V0's final board plate is front_board_plate_v3: the standoffs are built in as 10 bosses, and the 10 loose printed standoffs are not used. Screws: the controller's perfboard 2 x M2.5 x 12, the CAN board 4 x M2.5 x 10 (an x 12 would come out of the front face), the regulator 4 x M2.5 x 12, each through its board into the insert at a boss top.

Parts and hardware:

- 1 x Pololu D42V55F5 5 V regulator
- 1 x Teensy 4.0 on its perfboard
- 1 x Waveshare SN65HVD230 CAN board

### 118. Board screws: M2.5 through each board into the inserts at the boss tops

Screw the controller's perfboard down before you plug the Teensy in: its two screws sit under the Teensy.

Parts and hardware:

- 6 x M2.5 × 12 socket head
- 4 x M2.5 × 10 socket head

### 119. The regulator's two leads to the Teensy's board, 22 AWG: black to the ground row, red taped off

Soldered on the bench with the regulator board (step 116); this shows where they lie once the boards are down. Black: the regulator's ground run to the Teensy board's ground row. Red: its end stays taped, off the Teensy's 5V pin for good. The Teensy stays powered by its USB cable from the Pi, so its power trace never needs cutting.

![figure w_teensy_5v](docs/fig/w_teensy_5v.svg)

*Black to the ground row. Red taped off, for good.*

Parts and hardware:

- Teensy's red lead: 22 AWG red, about 80 mm (its end taped off, for good)
- Teensy GND: 22 AWG black, about 90 mm (the Teensy board's ground row)

### 120. Soldering: extend the 3 motor leads, because they do not reach the terminal block *(by hand)*

Your 3 motor leads are too short, so each one gets a soldered extension before it goes to the ODrive. 1. With the motor on, hold each lead along its route to the block and measure what is missing. The whole route is about 310-350 mm in the model, an estimate. Add 30 mm for the joint and the last bend. 2. Cut 3 pieces of silicone wire at least as thick as the leads: your 10 AWG if the leads are no thicker, but first try one with its ferrule in the ODrive block: its wire window is only 3.4 mm wide by 4.6 mm tall, and 10 AWG is at its limit. If it will not go: a short 12 AWG tail is only right if your motor's own leads are 12 AWG or thinner, so the run gets no thinner than the motor. If they are thicker, stop. Mark each end so you can tell them apart. 3. Slide about 40 mm of heat-shrink onto the lead first. Strip 12 mm off each end, lay them side by side, twist them together, and solder until the solder flows right through the joint. 4. Slide the heat-shrink over it and shrink it. Use 2 layers if you have them. Then pull on the joint: motor current runs through it, so it must not be only twisted. Solder is the plan; a proper crimp splice in the wire's size, with its matching tool, would also do. 5. Put the 3 joints at different places along the route, so they do not lie side by side, and keep them out of bends and away from anything that turns. Tie the 3 leads together, and put a ferrule on each far end. The 6-wire plug: do not pull on it. Route it first by the shortest way, with a little slack at both ends and tied down so nothing tugs at the motor. If it only reaches when tight, extend those wires the same way with thin wire, one at a time, keeping each wire to its own colour.

![figure w_motor_leads](docs/fig/w_motor_leads.svg)

*The joint, one lead at a time, and the 3 joints staggered along the route.*

## 17. Wiring: the screen to the Pi

### 121. Screen to Pi, on the bench: the flat HDMI cable (slim HDMI-A plug in the screen, micro-HDMI into the Pi's HDMI 0) and the USB-C to USB-A cable

Both ends are in the left cover, so plug them in now: the flat cable runs straight back under the Pi's edge ports; the USB cable carries the screen's touch and its power, from its USB-C (top edge) to the Pi's second USB stack. Both plugs are right-angle, so the cables leave sideways.

V0 as built: The screen's touch only works with the selector switch on its back set to USB (it came set to I2C); set it, then replug its USB-C. The screen's USB-C socket faces up with about 12 mm of room under the cover, so a right-angle plug does not fit: an up-angled flat (FPC) USB-C cable does.

![figure w_screen_pi](docs/fig/w_screen_pi.svg)

*The 2 cables, on the bench.*

Parts and hardware:

- USB cable, screen to Pi: USB-C to USB-A, both right angle, about 140 mm (touch and the screen's power)
- Flat HDMI cable kit: slim HDMI-A plug, micro-HDMI plug, 4 cm flat cable

### 122. The app on the touch screen *(by hand)*

The Pi app and its kiosk on the screen: [pi-app/README.md](pi-app/README.md).

## 18. Wiring: the fuse block, the charge port and the ODrive

### 123. The fuse block: what is live, and the cover under its nut *(by hand)*

The block, its 40 A fuse, the fender washer and the M5 screw went in with the battery-end piece (steps 18-20). Before any wire goes on: turn the unit over, press a square of 2 mm foam over the nut's pocket and tape over it, two layers, if it is not done yet. That screw is pack + whenever pack B is plugged in, and its tip sits flush with the unit's underside: never set the unit on metal without that cover. With pack B or the charger in, the bar, the washer, the screw and its rings are live, fuse or no fuse. The stud is live only through the fuse. So pack B's plug and the charger both come out before any tool touches the block: the charger feeds the bar too. One tool at a time. Pack B's plug goes in last. The fan sits just over the stud. If it touches the stud or nut, leave the fan out of its bracket for now.

![figure w_harness_first](docs/fig/w_harness_first.svg)

*Everything you wire for the bench test, on one page. Tap it and zoom in.*

![figure w_fuse_block](docs/fig/w_fuse_block.svg)

*The fuse block: what goes on the bar, what goes on the stud, and what is live.*

Parts and hardware:

- Blue Sea 5191 MRBF fuse block
- Blue Sea 5176 40 A fuse

### 124. Charge port: the 10 A holder's own leads from the port's + to the fuse block's battery end, − to the WAGO (port 3); the port waits out of the back

The 10 A fuse stays out until you charge. One of the holder's own leads goes straight into the port's + cup, with no wire in between: read the marks on your port, strip a quarter inch, heat-shrink on the lead first, fill the cup with solder, push the lead in, hold it until it sets, then shrink the tubing over the cup. Tie the holder down with a cable tie, to the port's housing or the shelf, so it never hangs on that joint. Its other lead runs to the battery end's M5 screw. If it reaches with about an inch of slack, the ring goes straight onto it. Too short: solder on red 18 AWG, with heat-shrink. Its end gets a red #10 (M5) heat-shrink ring: strip a quarter inch, crimp the barrel hard, shrink the sleeve, no solder, tug. This lead is live whenever pack B is plugged in, and no fuse protects it: keep it short, away from sharp edges and the drum, and tie it down. The ring goes on the fender washer, under the M5 screw's head, loose: the pack lead's ring goes on top of it later. Port −: black 18 AWG, about 6 in, from the − cup to port 3 of the − WAGO. Solder the cups on the bench, before the port goes in the panel (step 171). The model draws 16 AWG and a separate red wire at each end of the holder, about 40 and 120 mm: yours are the holder's own leads.

![figure w_port_leads](docs/fig/w_port_leads.svg)

*The charge port: + through the 10 A fuse to the battery end, − to the WAGO.*

Parts and hardware:

- Port + to the 10 A holder: the holder's own lead (soldered in the port's + cup)
- Port − to the WAGO: 18 AWG black, cut about 150 mm (6 in) (the port's − cup, WAGO port 3)
- 10 A holder to the fuse block's battery end: the holder's own lead, or red 18 AWG (red #10 (M5) heat-shrink ring, under the M5 screw)
- Inline MINI fuse holder, 10 A fuse (58 V)

### 125. The charger's plug: its own plug off, an XT60 male lead on *(by hand)*

The 42 V charger comes with barrel and prong plugs, and none of them is an XT60, so it can't go into the port as it ships. Unplug it from the wall, cut its plug off, strip both wires a quarter inch and keep them apart. Before you solder, meter which wire is plus: charger in the wall, meter on DC volts across the two wires. Reading plus 42, the red probe is on plus. Mark that wire, then unplug the charger. No reading: stop, and don't solder. Solder on the male lead of an XT60 pair: its red to plus, its black to minus, each joint in heat-shrink.

### 126. Motor phases: 3 leads from the motor's lead exit, through the grommet in the face plate, along the floor to the ODrive's terminal block (A, B, C)

The block has 5 screws, in this order: A, DC−, B, DC+, C. Motor leads go only on A, B and C. Your APS 8072S leads are red, black and yellow, and those colours do not mean + and −: no motor lead goes on DC+ or DC−. Any lead on any of A, B, C: ODrive says they can go in any order, so there is nothing to swap afterward. The pictures use yellow on A, black on B, red on C. Each wire goes in the side of the block, strip 8 mm, a ferrule on it, the screw on top to 0.5 N·m. If you ever swap them after calibrating, calibrate again.

![figure w_odrive_block](docs/fig/w_odrive_block.svg)

*The block: A, DC−, B, DC+, C. Learn this one first.*

![figure w_phases](docs/fig/w_phases.svg)

*The 3 motor leads go on A, B and C.*

Parts and hardware:

- Motor lead, black: the motor's own, measure it, about 310 mm (ferrule at B)
- Motor lead, yellow: the motor's own, measure it, about 315 mm (ferrule at A)
- Motor lead, red: the motor's own, measure it, about 345 mm (ferrule at C)

### 127. ODrive power, 10 AWG: DC+ from the fuse block's stud to the DC+ screw, DC− from the WAGO (port 5) to the DC− screw

Pack B's plug and the charger out. The screws, counting from A at the J8 end: A, DC−, B, DC+, C. DC+: red 10 AWG, about 3-1/2 in: hold it from the fuse's stud to the ODrive before you cut. A ferrule on one end, and on the other a yellow 5/16 in heat-shrink ring: crimp its barrel hard, then shrink the sleeve, no solder. The ferrule goes in the DC+ screw, the fourth, 0.5 N·m. On the stud, in this order: the fuse, the ring, then the block's nut, so DC+ is fed through the 40 A fuse. If yours came with a washer, it goes under the nut. Snug, not hard. DC−: black 10 AWG, about 5 in, a ferrule in the DC− screw, the second, the other end in port 5 of the − WAGO (bare, strip 12 to 14 mm). The ODrive cannot take reversed polarity. The model's DC+ run is about 30 mm and its DC− about 95.

![figure w_dc_leads](docs/fig/w_dc_leads.svg)

*DC+ from the fuse's stud to the fourth screw, DC− to the second.*

Parts and hardware:

- ODrive DC−: 10 AWG black, cut about 130 mm (5 in) (WAGO port 5, ferrule at the DC− screw)
- ODrive DC+: 10 AWG red, cut about 90 mm (3-1/2 in) (yellow 5/16 in heat-shrink ring on the fuse stud, ferrule at the DC+ screw)

### 128. Check DC+ and DC−, then check for a short *(by hand)*

Battery unplugged: pack B's plug and the charger out. Before pack B is ever plugged in, check the two DC screws. Meter on beep: one probe on the fuse's stud, the other on the DC+ screw. It must beep steadily. Then port 5 of the − WAGO to the DC− screw: a steady beep again. If your board prints the names beside its block, they must match. A beep that dies away means a lead is on the wrong screw. Stop: don't plug pack B in until both leads beep steadily, each on its own screw. Then the fuse's stud to the − WAGO. A short beep that dies away is fine. A steady beep is a short: stop. Don't connect anything until it's gone.

## 19. The packs

### 129. 1 mm EVA hold-down pads: stick them under the two cradle roofs

Parts and hardware:

- Print: `battery_hold_down_pad`

### 130. Pack A (bottom), in from the front through the cradle, leads first

Watch and rings off, one tool at a time. A foam pad goes down first. Then pack A, its leads at the fuse block end, under the straps of the right side. Every bare lead end stays taped, so no two can touch. The Thunder Power packs are 5-7 mm taller at their lead end than the bay was drawn for: they sit tight under the lead-end strap (KNOWN_ISSUES.md).

Parts and hardware:

- 1 x Thunder Power TP3300-5SR70 pack

### 131. 2 mm EVA separator

Parts and hardware:

- Print: `battery_separator_pad`

### 132. Pack B (top), in from the front

On the foam sheet, its leads at the fuse block end the same way, every bare end taped. Check the ODrive's end: its printed bracket (versions 5 and 6) holds it 2 mm nearer the packs than the model, and its terminal block then stands 1.2 mm into the model's space for them. If a pack presses on the block or a lead is pinched there, stop.

Parts and hardware:

- 1 x Thunder Power TP3300-5SR70 pack

### 133. Read each pack: 17.5 to 21 V at its balance plug *(by hand)*

Meter on DC volts. Probes in the two end holes of a pack's balance plug: black at its black wire, red at its red. Each pack reads 17.5 to 21 V. Read both now, before they're joined. A pack outside that range: stop, and don't join them.

### 134. Pack B's plug and the pack lead: a female EC5 on pack B's red, and a red 10 AWG lead with the male EC5 to the fuse block's battery end

The one plug is the packs' off switch. Pack B's red lead gets the female EC5, the one with the socket: heat-shrink on, strip a quarter inch, fill the cup with solder, push the lead in and hold it until it sets. Push the contact into its housing from the back until it clicks, then shrink the tubing over the back. Pack B's black stays taped. The pack lead: red 10 AWG, about 8 in, the male EC5 soldered on one end, and on the other a yellow #10 (M5) heat-shrink ring: crimp it, then shrink it. Take the M5 screw out once more: this ring goes on top of the charge ring, and the screw goes back through both. Now tighten it, snug. Keep this plug out of pack B's until the power-on step (step 148). The model draws the lead about 165 mm long and an EC5 on every pack lead: yours has one EC5 pair, on pack B's red.

![figure w_packs](docs/fig/w_packs.svg)

*The two packs: the EC5, the pack lead, the series link, B− and C−.*

Parts and hardware:

- Pack lead: 10 AWG red, cut about 200 mm (8 in) (male EC5 for pack B's plug, yellow #10 (M5) heat-shrink ring at the fuse block)

### 135. B− first: pack A's black and the BMS's 2 blue B− leads in the B− WAGO *(by hand)*

B− goes on first, so the board has its ground before any sense wire: it says Step 1 beside it. The BMS sits on cardboard by the pack bay, label up. Its two black C− leads stay taped until their step, and pack B's plug stays out. Trim the two blue B− leads to 7 in each and strip half an inch off both. They join pack A's black in a lever nut, the B− WAGO, outside the unit, beside the BMS, on its own piece of cardboard: untape pack A's black, lead it out to the WAGO and strip half an inch. Lift three levers, push one wire fully into each port, close each lever, and tug each wire. Two ports stay empty. Tie the B− WAGO to its cardboard so it never hangs on the leads. The model has no B− WAGO: it draws one lead from pack A's black straight to the BMS.

![figure w_packs](docs/fig/w_packs.svg)

*The two packs: the EC5, the pack lead, the series link, B− and C−.*

### 136. Series link: pack A's red to pack B's black, soldered: one 42 V pack

The series link joins the two packs into one, about 42 V full. This wire is live: tape every other bare pack end. Use the bigger tip, about 400 °C (a usual starting point, not measured by us). Heat-shrink on, then pack A's red lead and pack B's black lead, side by side: solder right through, and shrink. Too short to meet? Add a piece of 10 AWG. The model draws a 55 mm lead with an EC5 pair: yours is soldered.

Parts and hardware:

- Series link, pack A's red to pack B's black: the packs' own leads (soldered, heat-shrink)

### 137. Check the whole pack: pack B's plug to a B− pad, 35 to 42 V *(by hand)*

Meter on DC volts: red probe into pack B's plug, black on one of the BMS's B− pads. 35 to 42 V means both packs, the series link and the B− WAGO are good. Anything else: stop, and don't go on until it reads right.

## 20. The BMS

### 138. How the BMS connects (read this before you solder) *(by hand)*

Each pack's balance plug takes a 5S JST-XH extension cable: the end that fits plugs onto the pack, and the other end is cut off. From the black end, each pack's wires are black, white, blue, orange, yellow and red. At full charge, pack A's read 0 to 21 V from its black, and pack B's 21 to 42 V, against pack A's black. The BMS's harness is two plugs with loose wires, B0 to B17. Each harness wire you use gets one solder joint to one balance lead wire, with heat-shrink. This is JBD's own 10S wiring for this board: B9 and B16 share one joint, with pack B's yellow wire; B10 to B15 aren't used, each is cut and capped; pack B's black wire is taped off. Nothing solders to the BMS board. The harness's two plugs only click into its sockets, and they go in last: the small one into BC17, the big one into BC0. UART stays empty; SW is for the power button (step 172). The BMS stays off until the harness is plugged in: with only B− and C− connected, it passes no power. The model draws the packs' balance leads straight into the BMS: yours are the extension leads and this harness.

![figure w_bms_harness](docs/fig/w_bms_harness.svg)

*Every harness wire, B0 to B17, and what it joins.*

### 139. Which end of each plug is B0, then cut B10 to B15 *(by hand)*

Find which end of each plug is which, so no wire lands on the wrong pin. On yours, each plug has a black wire at one end and a red one at the other, with white between. The board prints the pin names by its sockets: B17 to B11 along the small one, B10 and BC0 at the ends of the big one. Hold each plug up to its socket, the way it goes in, without plugging it in. The wire at BC0 is B0. The wire at B17 is B17. On the big plug, B0 should be the black wire. On the small plug, B17 should be the red one. If yours differ, stop, and don't solder. Six harness wires aren't used: B10 on the big plug, and B11 to B15 on the small one. Cut each about an inch from its plug, heat-shrink over each cut end on its own, so no two can touch.

### 140. The two extension leads: the end that fits the pack stays, the far end comes off *(by hand)*

Your balance leads are two 5S JST-XH extension cables. Push one end onto pack A's balance plug: only one end fits. Then pull it off again, so nothing you cut or solder is live. Cut the other end off, close to its plug, and strip a quarter inch off each loose wire. Do the same with pack B's extension. Its own colours may not match the pack's. Go by position from the black wire: wire one lines up with the pack's black. Then meter each, on beep: one probe in its plug hole, the other on the loose wire.

### 141. The harness joints: pack A to B0-B5, pack B to B6-B9, B16 and B17 *(by hand)*

Both extensions stay off the packs, so nothing you solder is live, and the harness stays out of the BMS until every wire is checked. Pack A, by the pack's colours: black joins the harness's B0 wire, white B1, blue B2, orange B3, yellow B4, and red B5. Pack B's extension: its black wire is the same point as B5, through the series link, so tape it off. Its white joins B6, blue B7 and orange B8, on the big plug. Its yellow joins two harness wires in one joint: B9, on the big plug, and B16, on the small plug: twist the three together, solder, and shrink. Its red joins B17: the top of the pack. Every joint soldered, with heat-shrink. A GOOD JOINT (in the picture): about 350 °C for leaded solder, 380 °C for lead-free (usual starting points, not measured by us). Wipe the tip, melt a little solder on it until it's shiny. Heat-shrink on first, well back. Fresh copper, 1/4 in, twisted, with flux; an old tinned end that won't take solder: cut it off, strip fresh. A dab of solder on the tip, its side under the wire 1 to 2 s, then feed the wire, not the tip. Tin both, lay them side by side, heat until it runs together, hold still 3 s. Good: smooth, strands show, survives a tug. A ball on top: flux, and reheat. Find any loose solder balls before you plug anything in. SOLDERING TOOLS: an iron you can set in degrees; chisel tips about 2.4 mm (small wires) and 3.2 mm or wider (10 AWG), from the iron's own series: check its manual (900M-series irons: 900M-T-2.4D and 900M-T-3.2D); 63/37 rosin-core solder about 0.8 mm; no-clean rosin flux, never plumber's flux; brass wool; a third hand or clamp; heat-shrink; safety glasses; a fan or open window.

![figure w_bms_harness](docs/fig/w_bms_harness.svg)

*Every harness wire, B0 to B17, and what it joins.*

![figure w_solder_joint](docs/fig/w_solder_joint.svg)

*A good solder joint.*

### 142. Check each harness wire, before the plugs go in *(by hand)*

Plug pack A's extension onto pack A, and pack B's onto pack B. The harness stays out of the BMS. Meter on DC volts, black probe in B0's hole on the big plug. Red in each hole along: each reads about 4 V more, up to B8. B9 and B16 read the same, about 4 V above B8. B10 to B15 read nothing steady: they're cut. B17 reads the whole pack, 35 to 42 V. A wrong reading: stop: one wire on the wrong pin can kill the BMS. Keep the harness out until every wire reads right. All good: check each wire's colour and B number against the picture, one by one, before the plugs go in.

![figure w_bms_harness](docs/fig/w_bms_harness.svg)

*Every harness wire, B0 to B17, and what it should read.*

### 143. Harness in: BC17 first, then BC0 within 5 seconds. Then the 2 probes, one on each pack *(by hand)*

B− went on first, so the board has its ground. Now push the harness's small plug into BC17 until it clicks: JBD's order for this board is BC17 first. Then, within five seconds, the big plug into BC0. Any later, and the BMS reads only the low cells: if the app shows cells missing, unplug both, and start again with BC17. They only click in: nothing solders to the BMS. The NTC plug is already in. Four black wires leave it: 2 probes, 2 wires each. Tape one tip to pack B's lead end, low, by the foam, and the other to pack A's, so the BMS feels both packs. Only one tip on tape that one to pack B. UART stays empty; SW is for the power button (step 172).

### 144. C− last: the BMS's 2 black C− leads to the WAGO, ports 4 and 2 *(by hand)*

The packs' current comes back through C−, so it goes on once the rest is wired. Untape the BMS's two black C− leads. Trim both to 7 in, and strip half an inch off each. One goes into port 4 of the − WAGO, the other into port 2. Tug each one. The model draws one lead, to port 4.

## 21. Wiring: the controls

### 145. CAN from the CAN board to the ODrive *(by hand)*

CAN H to CAN_H, CAN L to CAN_L, CAN GND to CAN GND. The ODrive's CAN headers, J9 and J13, take a 4-pin Molex Nano-Fit, not JST-GH: a JST-GH CAN cable is for the S1 and Micro and does not fit the Pro's CAN headers. ODrive's connector pack for the Pro should have the plug: its 2 x 2 housing and pre-crimped leads, so no crimper. Pin 2 CAN_H, pin 4 CAN_L, pin 3 CAN GND, and pin 1 stays empty. H and L go under the CAN board's two screws; the plain GND lead goes in the hole beside the Teensy's GND on its board, bridged to it. Next to the CAN sockets on the ODrive is a tiny switch with two levers: slide the top one, marked TRM, to on, and leave the bottom one on RUN. Everything off, the plug clicked in: H to L at the CAN board reads about 60 ohm. About 120: TRM is off, or the plug or a wire isn't connecting. Close to zero: CAN H and CAN L touch somewhere: stop. Do not connect H or L to the Teensy directly.

![figure w_can_bus](docs/fig/w_can_bus.svg)

*CAN to the ODrive, with its Nano-Fit plug and the 60 ohm check.*

Parts and hardware:

- CAN H, L and GND to the ODrive: twisted, with GND alongside, about 360 mm (Nano-Fit 4-pin plug at the ODrive)
- 4-pin Molex Nano-Fit plug (J9 or J13) (the 4-pin housing from ODrive's connector pack for the Pro; a JST-GH cable does not fit)

### 146. The ground link, 18 AWG: the regulator's ground run to the WAGO (port 1)

The ground link went on the regulator's ground run with the board (step 116): black 18 AWG, 19 in. Its free end, stripped half an inch, goes in port 1 of the − WAGO. It's the only ground link: the ODrive's CAN ground has to meet DC− at one point. Don't add another. Keep this run clear of the 2 screen mounts: the model routes it through where they now sit, and the wire is flexible, so push it round them.

![figure w_ground](docs/fig/w_ground.svg)

*The grounds: one link, one star point.*

Parts and hardware:

- Ground link, regulator GND to the WAGO: 18 AWG black, about 435 mm (WAGO port 1)

### 147. USB from the Teensy to the Pi, and the Pi on its own supply *(by hand)*

A micro-USB data cable (a charge-only one will not do) from the Teensy to a right-angle adapter in the top port of the Pi's blue USB pair, with the left cover still on the bench beside the unit. Power the Pi from its own USB-C supply. The Teensy runs from that USB: its trace stays uncut and nothing goes on its VIN pin.

V0 as built: At the end, with the Teensy dead, the ESP32-S3 board's USB port (the one marked USB, not UART) went to the Pi instead.

![figure w_usb_first](docs/fig/w_usb_first.svg)

*USB from the Teensy to the Pi. The Teensy's VIN pin stays empty.*

## 22. Power on, the BMS settings and charging

### 148. Power on: pack B's plug in, then read it: 35 to 42 V *(by hand)*

Rope slack, and the motor free to turn, in case anything moves. Push pack B's plug into the pack lead, firmly. A small spark is normal. Meter on DC volts: red on the fuse's stud, black on the BMS's C− joint. 35 to 42 V: power's on. Zero: the 40 A fuse may be blown, a lead may be loose, or the BMS is asleep. Only if it read zero: pull pack B's plug. Meter on beep, the fuse block's bar to its stud: it must beep. Tug every lead. Plug back in. Still zero: 10 A fuse in, charger into the port, then the wall. After ten seconds, wall first, then the port. Read it again. Still zero: stop, pull pack B's plug, and leave it out. To turn the power off, pull pack B's plug, with the rope still. If the charger is in, unplug it too.

### 149. BMS settings, in the JBD app: 10 cells first, then this list *(by hand)*

Put the JBD app (Xiaoxiang) on your phone. It finds the BMS by Bluetooth: pick the one whose address matches its label. Before anything else, its cell count must read 10. If it doesn't, stop, and don't charge. Then set these. Cell over-voltage 4.25 V for 2 s, released at 4.15. Pack over-voltage 42.5 V. Cell under-voltage 3.0 V for 2 s, released at 3.3. Pack under-voltage 30 V, released at 33. Charge over-current 20 A, with the longest delay. Charge only between 0 and 45 °C. Balance from 3.95 V. Leave discharge over-current and short-circuit as the board came. Calculated, not bench-tested. If the app won't take a value, or shows a different cell count, stop: pull pack B's plug, and leave it out.

### 150. Charging: port first, then the wall. Stay close *(by hand)*

To charge: 10 A fuse in, the charger into the port, then into the wall. Stay close the whole time, and never charge below freezing. The charger stops at 42 V. For every day, stop at 41, so the packs keep room for the motor's braking energy. Unplug from the wall first, then the port.

## 23. First pull: setting up the ODrive

### 151. Set the ODrive's limits for the two packs *(by hand)*

Measure the packs first, every time: 35 to 42 V, or do not plug them in. The ODrive's USB can't be reached in the unit (about 5 mm in front of it, to the lead screw's holder), so V0 set the ODrive up over CAN. Bus voltage trips for the two TP3300-5SR70 packs, as saved on V0 for its bench tests: over-voltage 43.5 V, under-voltage 33 V (the notes had planned 44.5 V and 30 V; calculated, not bench-tested; both are trips, not clamps). Keep the motor current limit low: this is a printed fit test. Turn the drum by hand first.

### 152. Set up the ODrive once, with the rope slack *(by hand)*

ODrive firmware 0.6.12, CAN node 0 at 250 kbit/s, its watchdog on. Then motor and encoder calibration, and save. On V0 the encoder magnet sat a little off centre, and the ODrive's normal encoder calibration (about 1 turn) failed with "pole pairs do not match"; a longer scan (about 3 turns) passed. Until then the drive reported torque but the motor made almost none.

### 153. The controller's firmware *(by hand)*

The ESP32-S3 firmware V0 ran, and how to build and flash it: [firmware/README.md](firmware/README.md).

### 154. The app and the controller *(by hand)*

The Pi app talks to the ESP32-S3 over USB: [pi-app/README.md](pi-app/README.md). Neither is commissioned for general use.

## 24. First pull: a few pounds

### 155. First pull, a few pounds *(by hand)*

Measure the packs first, every time: 35 to 42 V. Clamp the base to the bench or mount it on the rack. Stand out of the rope's line, with pack B's plug in reach: pulling it, with the rope still, is the off. On V0 the zero was found by reeling the rope in until its knot and carabiner stopped at the exit. V0 reached 10 lb sets on the bench; a set ended in a fault that dropped the pull to zero mid-rep (KNOWN_ISSUES.md).

## 25. Later: the motor temperature sensor

### 156. Motor temperature sensor: later, before more than 10 lb *(by hand)*

**Not done on V0.**

V0 ran without a motor temperature sensor. The motor's maker lists hall sensors and no temperature sensor; the motor's 6-wire sensor cable was never identified. Look for a sensor first, pack B's plug out: meter on ohms, between each two wires of that cable. A steady number that falls as you warm the motor with your hand is a temperature sensor.

![figure w_motor_face](docs/fig/w_motor_face.svg)

*Your motor's lead face: 3 phase leads, and a black sleeved sensor cable.*

### 157. Motor temperature sensor: a 10 k NTC on the windings *(by hand)*

**Not done on V0.**

Meter on ohms: about 10,000 at room temperature, less when you hold it. Solder a 26 AWG wire to each of its two leads, heat-shrink over each joint; enamelled leads: scrape the ends bright first. The wires follow the motor leads to the ODrive: the drawn run is 310 to 350 mm, so cut about 460 (18 in) and hold it along the route first. Pack B's plug and the charger out. Slip the bead in through a lead slot in the motor's face, onto the copper you can see there. Can't reach the slot with the motor on its plate: loosen the coupling, and take out the motor's 4 screws first. The can around the windings turns: the sensor and its wires must never reach it. Fix the bead with a small blob of high-temperature epoxy that doesn't conduct, and let it cure. Tie the pair to the motor leads just outside the motor, so nothing pulls on the bead. Turn the motor by hand, all the way round: nothing rubs. Meter on beep, each wire to the motor's body: silent.

![figure w_motor_ntc](docs/fig/w_motor_ntc.svg)

*The sensor, its 2 longer wires, and where the bead goes.*

Parts and hardware:

- 1 x 10 k NTC sensor
- High-temperature epoxy that does not conduct (check)
- 1 x 2 wires, 26 AWG, about 460 mm (18 in)

### 158. Motor temperature sensor: its 2 wires to the ODrive's J8, holes 7 and 14 *(by hand)*

**Not done on V0.**

Pack B's plug and the charger out. At the ODrive end, solder on two halves of a crimped lead from ODrive's connector pack for the Pro, with heat-shrink. They go in a 14-hole plug (Molex Nano-Fit 105308-1214, contacts 105300-1200): its back toward you, latch on top, the left column, 7 on top and 14 under it. Either wire in either hole: ODrive says polarity doesn't matter. No 14-hole plug in your pack: stop. The plug goes into J8, the widest socket, the lowest on your ODrive, until it clicks. Nothing else goes on: the ODrive has its own 1 k resistor for it. The setting comes with the ODrive's setup over CAN: type NTC, 10 k at 25 C, and the beta from the sensor's own listing (3950 is an estimate: check it). It must read room temperature before any pull.

![figure w_thermistor](docs/fig/w_thermistor.svg)

*The 14-hole plug from its back, and J8 on the ODrive.*

## 26. Later: the regulator's power and the fan

### 159. Regulator power, 18 AWG: from the fuse block's stud to the 3 A inline fuse, on to the regulator's VIN lead

Everything from here waits until the bench test on USB power works. Pull pack B's plug, and keep the charger unplugged, before you start. The 3 A fuse holder goes in the unit, beside the fuse block, its fuse out, tied down, clear of the drum. (The model lays it along the top of the battery-end piece, over the drum bearing.) Fuse feed: red 18 AWG, about 5 in, a red 5/16 in heat-shrink ring crimped on one end. Fuse nut off, the ring on top of the DC+ ring, nut back on, snug: the regulator is fed through the 40 A fuse. Solder the other end to one of the holder's leads, and heat-shrink it. The holder's other lead is soldered to the regulator's VIN lead, under heat-shrink. Then the 5 V check: battery unplugged, 3 A fuse in, pack B's plug in, about 5 V at the board. Unplug the battery, then pull the fuse. Anything but about 5 V: stop, and don't connect anything to it. Measure the packs first, every time: 35 to 42 V, or do not plug them in. Keep this run clear of the 2 screen mounts: the model routes it through where they now sit, and the wire is flexible, so push it round them.

V0 as built: Done on V0: the Pi then ran from the packs through this regulator (step 164). Its push-on leads to the Pi's pins were too weak: the Pi kept reporting under-voltage (KNOWN_ISSUES.md).

![figure w_wire_list_final](docs/fig/w_wire_list_final.svg)

*The wires for this stage: gauge, colour and cut length.*

![figure w_reg_power](docs/fig/w_reg_power.svg)

*In through the 3 A fuse.*

![figure w_reg_check](docs/fig/w_reg_check.svg)

*Check the 5 V before any load goes on.*

Parts and hardware:

- Regulator feed, fuse stud to the 3 A fuse: 18 AWG red, cut about 130 mm (5 in) (red 5/16 in heat-shrink ring on the fuse stud)
- Regulator VIN, from the 3 A fuse: 18 AWG red, about 330 mm (soldered at VIN)
- Inline MINI fuse holder, 3 A fuse (58 V)

### 160. Fan leads, 24 AWG: 5 V and GND from the regulator to the Noctua's lead

The run is about 435 mm, so cut 480 each: extend the fan's own lead (solder and heat-shrink), red to 5 V, black to GND, its yellow RPM wire taped back and not used. It leaves the fan's top-left corner, between the WAGO bracket and the charge fuse holder, and runs forward along the top to the regulator. Keep this run clear of the 2 screen mounts: the model routes it through where they now sit, and the wire is flexible, so push it round them.

V0 as built: At the end the fan was taken out of its frame to make room for the fuse holders' wires.

![figure w_fan](docs/fig/w_fan.svg)

*The fan: red, black, and yellow taped back.*

Parts and hardware:

- Fan 5 V: 24 AWG red, about 435 mm (joined to the fan's red wire)
- Fan GND: 24 AWG black, about 435 mm (joined to the fan's black wire)

## 27. The BMS goes up into the right cover

### 161. BMS up to the right cover ceiling

**Not done on V0.**

On V0 the BMS stayed outside the unit, on cardboard by the pack bay, label up. The right cover's ceiling is where the CAD model places it: hold its leads along their runs first, and if one won't reach, stop.

Parts and hardware:

- 1 x JBD BMS, SP17S005 (10 cells)

### 162. BMS: 4 × M3 × 12 countersunk from above, washers and nuts below

**Not done on V0.**

Parts and hardware:

- 4 x M3 × 12 flat head
- 4 x M3 washer
- 4 x M3 nut

## 28. The covers close over the wires, and the exit goes on

### 163. Lower the two covers onto the base

The Pi's leads plug in as the left one comes down (step 164). The BMS is already wired: step 165 shows where its leads lie. The screen's are already in (step 121), the fan's too (step 160).

V0 as built: On V0 the covers could not close fully: the wires and fuse holders had no room planned, and the wires pressed on the gears (KNOWN_ISSUES.md).

### 164. As the covers come down: 5 V to the Pi's GPIO (a 1 × 3 Dupont housing on pins 2 and 6), and the Teensy's USB to the Pi

Unplug the Pi's own USB-C supply first, for good: 2 supplies must not meet. Plug these in with the left cover held a few centimetres up, then let it down. 20 AWG into the Dupont housing (5 V on pin 2, GND on pin 6, pin 4 empty), pushed up onto the pins from below; the USB cable's right-angle micro-USB into the Teensy, its USB-A into the Pi's upper port. Keep this run clear of the 2 screen mounts: the model routes it through where they now sit, and the wire is flexible, so push it round them.

V0 as built: The Pi's 5 V on these push-on leads dipped again and again: use short, thick, soldered leads or a locking connector.

![figure w_pi_gpio](docs/fig/w_pi_gpio.svg)

*Pin 2 and pin 6, the housing from below.*

![figure w_harness_final](docs/fig/w_harness_final.svg)

*The whole finished harness, on one page.*

Parts and hardware:

- Pi 5 V: 20 AWG red, about 145 mm (Pi pin 2)
- Pi GND: 20 AWG black, about 165 mm (Pi pin 6)
- USB cable, Teensy to Pi: micro-USB to USB-A, both right angle, about 185 mm (the Teensy's link to the Pi)
- 1 × 3 Dupont housing

### 165. As the right cover comes down: where the BMS's leads lie (they are already on)

Pack B's plug and the charger out. Nothing is joined here: the BMS is already wired (steps 135 to 144). This shows where the model lays its leads as the cover comes down; yours differ. The model has one lead from pack A's black to the BMS's B− and one P− lead to port 4 of the − WAGO, about 140 mm each: yours are the 2 blue B− leads to the B− WAGO and the 2 black C− leads to ports 4 and 2, 7 in each. The probes are two leads, 2 wires each: the model draws one. It has the packs' balance leads straight to the BMS, about 205 and 140 mm: yours are the extension leads and the harness. And it has no place for the B− WAGO, which the build-along keeps outside the unit on its cardboard. Hold your leads along these runs before the cover is down. If one won't reach, or the B− WAGO has nowhere to sit, stop.

Parts and hardware:

- B−: pack A's black and the BMS's 2 blue leads: the pack's and the BMS's own leads, blue cut to 7 in (B− WAGO, strip 1/2 in)
- C−: the BMS's 2 black leads: the BMS's own leads, cut to 7 in (− WAGO ports 4 and 2, strip 1/2 in)
- Pack A's balance lead: 5S JST-XH extension, soldered to the harness (harness to BC0)
- Pack B's balance lead: 5S JST-XH extension, soldered to the harness (harness to BC0 and BC17)
- BMS NTC leads: 2 probes, 2 wires each (the model draws one): come with the BMS, about 125 mm (one tip on each pack)
- NTC probes: 2, one taped to each pack (the model draws one)

### 166. Cover feet: M3 countersunk from below

Parts and hardware:

- 8 x M3 × 10 flat head

### 167. Exit swivel onto the centre cover: the 4 screw tips sticking out of the housing go through the wall's holes

The 4 × M3 × 40 you put in at step 49 stick out 9.3 mm behind the housing. Line their tips up with the 4 holes in the cover's wall and push the swivel straight back: the screws guide it onto the wall and on to the inserts in the fixed roller bracket's front face behind it.

The housing's rear stands on the wall; the swivel stays 8 mm off it.

### 168. Exit screws: tighten the 4 × M3 × 40 (in since step 49) into the bracket flange inserts *(by hand)*

They went in at step 49 and came through the wall at step 167: tighten them now (a 2 mm hex key) into the inserts. Flush in the version-3 retainer (Plate 21) they sit 2.8 mm further out than in the 1.2 mm one and still run 2.3 mm past the end of each insert, so every insert's full 4 mm of thread is used. One screw sits behind a pulley axle's nut: turn the swivel a little to get the key in.

### 169. Thread the rope *(by hand)*

Fit test: pull the rope by hand only.

From the bottom of the drum: between the travelling rollers, between the fixed rollers, into the exit on its axis, through the exit pulleys and the square of metal shafts.

Parts and hardware:

- Samson AmSteel-Blue 1/8 in rope

### 170. Cover backs: 5 M3 countersunk from the back (3 × 10, 1 × 14, 1 × 16)

Parts and hardware:

- 3 x M3 × 10 flat head
- 1 x M3 × 16 flat head
- 1 x M3 × 14 flat head

### 171. Charge port (XT60E-F) into the rear I/O panel

Pack B's plug and the charger out. Its 2 leads went on at the bench (step 124): read + and − moulded on it, and do not solder here. Push the port into the panel.

Parts and hardware:

- 1 x XT60E-F charge port

### 172. Power switch into the I/O panel (its nut inside), its 2 wires to the BMS's SW socket

Two wires, 26 AWG, cut about 170 mm (6-3/4 in): the model's run is 130 mm. Meter on beep, across the button's tags: the two that beep with the button in, and are silent with it out, take the wires, either way round, heat-shrink on each joint. A ring light's own tags stay empty. The other end is a 2-pin HY2.0 plug (2.0 mm), in SW, the 2-pin socket beside NTC: JBD's sheet for the SP17S005 calls it J4, SW+ and SW−. Not UART: that has 4 pins. None recorded as look in the BMS's box; none there, leave SW empty. Can't reach SW from here: plug it in before the covers come down, and feed the pair out through the panel's opening. THE SETTING: in the JBD app, function settings, Switch stays OFF for now: we're checking it for this board. Until it's on, the button does nothing. On JBD's other boards, with Switch on and the button out, the BMS stops feeding the unit; the packs, their plugs, the balance leads and the fuse block's battery end stay live, and charging can still pass. Pack B's plug stays the real off. Never press the button with the rope moving.

![figure w_power_button](docs/fig/w_power_button.svg)

*The power button: its 2 wires, its setting, and what it does not turn off.*

Parts and hardware:

- Power button to the BMS: 2 x 26 AWG, cut about 170 mm (6-3/4 in) (the 2 tags that beep, a 2-pin HY2.0 plug in SW)
- 12 mm latching push switch

### 173. Rear I/O panel into the back step

Use version 3 from Plate 21: one solid piece behind (on the Plate 9 panel the port frame and the two screw tabs hung on 0.2 mm bridges). The power switch's nut now tightens against its back, 6.1 mm behind the face, as the design has it (before there was 3 mm of panel and air): if your switch's thread is too short for that, leave the nut off for the fit test. Print it outer face down, with supports under the tabs and the port frame.

Parts and hardware:

- Print: `rear_io_panel_v3`

### 174. Charge port screws and panel tab screws

Parts and hardware:

- 2 x M2.5 × 5 flat head
- 2 x M2.5 × 5 socket head

## 29. The rack mount (the 10 lb test mount)

V0's printed version of the metal design's spring-latch rack mount (mating plate, rack cheeks, latch slider, trigger
link, finger bar and service lid) was replaced on November 24 by a plain printed mount for a 10 lb test, because the printed latch
pin would break under load. Steps 175-184 of the notes (the latch) are left out; these are the steps for the mount V0 ended with.
For a 10 lb test only. Calculated, not load-tested.

Printed: `rack_mount_10lb_test`, `rack_mount_nut_bar_left`, `rack_mount_nut_bar_right`.
Hardware: 4 x M4 nut, 4 x M4 x 25 flat head (M4 x 30 also fits; socket or button heads do not), a 1 in hitch pin with at least
106 mm (4-3/16 in) between its head and its clip hole, a 3 x 3 in rack upright.

1. Power off, pack B's plug out, unit flat on the bench. If the old latch parts are on the motor-end piece (lid, finger bar, link,
   slider, spring), take them out: the slider's tongue sits where the mount goes.
2. Press an M4 nut into each of the 4 hex pockets of the 2 bars (tape over them). With the covers open, lower the left bar (its 2
   holes 44 mm apart) between the two ribs behind the left pair of keyholes, and the right bar (holes 32 mm apart, nearer the ribs)
   behind the right pair: flat side on the wall, pockets toward the drum, bottom edge resting on the wall's foot.
3. From behind, push the mount's 4 pegs straight into the 4 keyholes until its plate lies on the wall. Nothing turns or drops: the
   pegs fill the whole holes. If one is tight, scrape the keyhole's edge; don't hammer.
4. 4 x M4 x 25 flat heads from behind, through the mount, into the nuts. Start all 4, then snug them crosswise, about 1 N·m.
5. Slide the cheeks over the bare 3 x 3 upright and push the 1 in pin through. Pull and lift the unit by hand before the rope goes on.
6. Test: pull straight out or up only, 10 lb at most, no yanks, a box or a strap under the unit. Do not pull down at the front: the
   front ends of the 3 ribs inside the frame, where they meet the base, are V0's weakest spot (the rib by the gears first). After the
   first few reps look at all three for a white line or a crack, and stop if there is one.
