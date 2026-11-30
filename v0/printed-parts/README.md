# V0 printed parts

> **Not recommended to build.** Every part here was a fit test, printed to check that the parts go together. Nothing here is load-tested; every rating is a design estimate.

The final as-built version of every printed part, one STL and one STEP each. **STL:** the file that was printed, its triangles unchanged (only its 80-byte header rewritten); "print" means it is laid on the bed as it was printed, "assembly" means it sits in its place in the unit (turn it in the slicer as the notes say). **STEP:** the same version as a solid, in the unit's own coordinates (x to the right, y to the back, z up, in mm), so all the STEP files open in place together. "Plate" is the print plate the version came from (V0 was printed on 44 plates; the plate files that can be shared are in [../print-plates/](../print-plates/)). **DXF:** a 2D section of every part (outline and holes) is in [dxf/](dxf/).

**Print settings used:** Bambu Lab P2S, 0.4 mm nozzle, 0.20 mm layers (0.12 mm where noted), 15 % infill, 2-3 walls, PETG (the first plates were PLA), supports only where noted. Heat-set inserts: brass, M2 L3 x Ø3.2, M2.5 L4 x Ø4.0, M3 L4 x Ø4.2, M4 L5 x Ø5.0, M5 L5 x Ø7.0; their holes are cut for these sizes. These settings check fit, not strength.

Checks on every file are in [../VERIFY_REPORT.md](../VERIFY_REPORT.md).

## Chassis

| File | Qty | Version | From | Print | Hand fixes on V0 | Notes |
|---|---:|---|---|---|---|---|
| `frame` (.stl, .step) | 1 | original (Oct 26) | Plate 1 | print: Underside down. 5 x M3 heat-set inserts (2 by the fuse pad, 3 for the rail). | 2 holes drilled through the base (3.4 mm) and countersunk from below for the left screw-end holder, with the drill template (build step 73). The motor screws go in the 4 diagonal holes (the 56 mm set); open a binding hole with a 5.5 mm drill. Press-fit dowel holes: open a tight one with a drill of the pin size rather than force it. | Base, rear wall and motor face in one print. It also has a second motor hole pattern (59 mm) that the APS 8072S does not use. |
| `side_left` (.stl, .step) | 1 | original (Oct 27) | Plate 2 | print: Underside down. 4 x M2 heat-set inserts (in the land, for the earlier service lid). | None recorded. | The motor-end piece (floor, rear wall, handle loop, rear housing). It still carries the pockets of the earlier spring-latch rack mount, which the 10 lb test mount no longer uses. |
| `side_right` (.stl, .step) | 1 | original (Oct 28) | Plate 3 | print: Underside down. 2 x M3 + 3 x M4 heat-set inserts. | Only 2 of the 3 lap screws go in (the step wall overhangs the third head by 2 mm). A square of 2 mm foam and 2 layers of tape cover the M5 nut pocket under the floor: the fuse block bolt there is live. | The battery-end piece (floor, step wall, bay wall, pack straps, fuse pad). The Thunder Power packs are 5-7 mm taller at their lead end than this bay was drawn for; a reprint with the strap 7 mm higher was drawn but never printed (see KNOWN_ISSUES.md). |
| `top_tie` (.stl, .step) | 1 | original (Oct 30) | Plate 6 | print: As laid. | None recorded. | Ties the fixed roller bracket to the rear wall over the traveller and the drum. |

## Enclosure

| File | Qty | Version | From | Print | Hand fixes on V0 | Notes |
|---|---:|---|---|---|---|---|
| `cover_left_v2` (.stl, .step) | 1 | v2 (Oct 31) | Plate 11 | print: Top down. 7 x M3 heat-set inserts. | None recorded. | Screen window open at the bottom, 7 vertical vent slots with 3.5 mm ribs. The Raspberry Pi hangs from bosses in its ceiling (M2.5 screws self-tap into 2.2 mm pilots). |
| `cover_right_v2` (.stl, .step) | 1 | v2 (Oct 31) | Plate 12 | print: Top down. 6 x M3 heat-set inserts. | None recorded. | 5 vertical grille slots over the ODrive. The BMS mounts to its ceiling (4 x M3 x 12 countersunk). |
| `rear_io_panel_v3` (.stl, .step) | 1 | v3 (Nov 1) | Plate 21 | print: Outer face down; supports under the tabs and the port frame. | If the 12 mm switch thread is too short for the 6.1 mm panel, its nut is left off. | Holds the XT60E-F charge port and the 12 mm push switch. |
| `screen_mount_left` (.stl, .step) | 1 | Nov 6 | Plate 31 / 32 | print: As laid. 1 x M3 heat-set insert in its leg. | None recorded. | With the right mount it replaces the original screen frame: both bolt to the screen's 4 spacers (M2.5 x 6). |
| `screen_mount_right` (.stl, .step) | 1 | Nov 6 | Plate 31 / 32 | print: As laid. 1 x M3 heat-set insert in its leg. | None recorded. | See screen_mount_left. |

## Drum

| File | Qty | Version | From | Print | Hand fixes on V0 | Notes |
|---|---:|---|---|---|---|---|
| `drum_v4` (.stl, .step) | 1 | v4, rope maze (Nov 1) | Plate 18 | print: Standing on its right flange, the maze facing up. 6 x M3 + 4 x M4 heat-set inserts in the left flange. | None recorded. | Ø12.4 bore for the 12 mm shaft. The rope enters a slot at the left flange's rim, runs in a wavy channel and its stopper knot sits in a pocket. |
| `rope_maze_plate` (.stl, .step) | 1 | Nov 1 | Plate 18 | print: As laid. | None recorded. | C-shaped clamp over the rope in the maze, 6 x M3 x 10 countersunk; its gap leaves the hub's pinch screw reachable. |
| `bearing_holder_left_v2` (.stl, .step) | 1 | v2 (Nov 1) | Plate 18 | print: Base down. | None recorded. | 6001 seat Ø28.45 with 0.6 mm lead-ins; the 2 cheek bolts level with the bearing's centre. |
| `bearing_holder_right_v2` (.stl, .step) | 1 | v2 (Nov 1) | Plate 18 | print: Base down. | None recorded. | See bearing_holder_left_v2. |
| `bearing_cheek_left_front_v2` (.stl, .step) | 1 | v2 (Nov 1) | Plate 18 | print: As laid. | None recorded. | Printed stand-in for a 2 mm steel cheek: it only holds the bearing's outer ring in. |
| `bearing_cheek_left_rear_v2` (.stl, .step) | 1 | v2 (Nov 1) | Plate 18 | print: As laid. | None recorded. | See bearing_cheek_left_front_v2. |
| `bearing_cheek_right_front_v2` (.stl, .step) | 1 | v2 (Nov 1) | Plate 18 | print: As laid. | None recorded. | See bearing_cheek_left_front_v2. |
| `bearing_cheek_right_rear_v2` (.stl, .step) | 1 | v2 (Nov 1) | Plate 18 | print: As laid. | None recorded. | See bearing_cheek_left_front_v2. |
| `cheek_nut_keeper` (.stl, .step) | 2 | Nov 1 | Plate 18 | print: Lip side down. Print 2. | None recorded. | Holds a holder's 2 M3 cheek nuts in hex pockets so only the bolt heads are turned. |

## Level-wind

| File | Qty | Version | From | Print | Hand fixes on V0 | Notes |
|---|---:|---|---|---|---|---|
| `drum_gear_27T` (.stl, .step) | 1 | 27T, captive nuts (Nov 7) | Plate 33 | print: As laid (PETG). No inserts: 4 M4 nuts in pockets. | Its goBILDA hub's 4 threaded holes were drilled through to 3/16 in (4.76 mm) so the bolts pull into the nuts. | Module 2.358, 1.0 mm backlash on purpose, on a goBILDA 1301 hub on the drum shaft. The file name of the source still says 81T: that was the first gear on this place. |
| `screw_gear_15T` (.stl, .step) | 1 | 15T, captive nuts (Nov 7) | Plate 33 | print: As laid (PETG). No inserts: 4 M4 nuts in pockets. | Its goBILDA Sonic Hub's 4 threaded holes were drilled through to 3/16 in (4.76 mm). | On a goBILDA 1309 Sonic Hub on the lead screw. 27:15 = 1.8:1 on 49.52 mm centres. |
| `screw_thrust_ring` (.stl, .step) | 1 | Nov 7 | Plate 33 | print: As laid. Grease both faces. | None recorded. | Sits between the 15T's hub and the tower in place of the inner F8-16M thrust bearing (the hub's bolt heads leave no room for the bearing's rim). |
| `gear_tie` (.stl, .step) | 1 | Nov 6 | Plate 29 / 32 | print: As laid. | If the cap is tight on the holder, sand its inside. | Caps the right bearing holder and holds an MR128ZZ on the lead screw, so the drum and the screw stay 49.52 mm apart when the printed frame flexes. No screws. |
| `screw_end_tower_v3` (.stl, .step) | 1 | v3 (Nov 6) | Plate 27 / 32 | print: On its side, as laid. 2 x M4 heat-set inserts up into its feet. | None recorded. | MR128ZZ seat with 3 crush ribs and a lip. |
| `left_screw_end_holder_L1b` (.stl, .step) | 1 | L1b (Nov 21) | Plate 44 | print: Upright, feet on the bed, supports off. 2 M3 nuts drop into its feet. | A flat filed on the front of its round boss (up to about 2.2 mm, from its left end to 2 mm short of the bearing seat): without it the left cover's screen mount hits it as the cover goes on (build step 103). | Holds the free end of the lead screw in an MR128ZZ and is the traveller's left stop. It replaced the far-end screw stand and a left tie. |
| `fixed_roller_bracket_v3` (.stl, .step) | 1 | v3 with rope guides (Nov 20) | Plate 43 | print: Front face down, 0.12 mm layers, tree supports. 4 x M3 (front face), 5 x M4 (2 back, 3 feet), 2 x M5 (top) inserts. | None recorded. | The "square frame": 2 pairs of 626ZZ rollers, with a small rope guide ("volcano") above and below the rope. |
| `traveller_frame_v4` (.stl, .step) | 1 | v4 with rope guides (Nov 20) | Plate 43 | print: Carriage plate down, tree supports. | The roller bolt holes (Ø4.2) were tapped M5. A shoulder hole that droops shut is cleared with a 1/4 in drill by hand. Tight carriage-screw counterbores: a 6 mm drill turned by hand, or a knife. The bottom rope guide was left as printed (a trim to 0.4 mm was drawn as a fallback). | Rides on the MGN15H carriage, carries the T8 nut and 2 pairs of 626ZZ rollers. |

## Exit swivel

| File | Qty | Version | From | Print | Hand fixes on V0 | Notes |
|---|---:|---|---|---|---|---|
| `exit_bearing_housing_v3` (.stl, .step) | 1 | v3 (Nov 1) | Plate 22 | print: Rear face down, bore upright. | If the carrier's hub is tight in the bearings, sand the hub lightly. | Two 16008-2RS seats at Ø68.8 (+0.8 mm) with a 0.8 mm lead-in. |
| `exit_front_retainer_v3` (.stl, .step) | 1 | v3 (Nov 1) | Plate 21 | print: Housing side down, countersinks up. | None recorded. | 4 mm plate; the 4 x M3 x 40 flat heads go through it and the housing into the fixed roller bracket. |
| `exit_rear_retainer_v4` (.stl, .step) | 1 | v4 (Nov 2) | Plate 26 | print: Hub side down, nut pockets up. | None recorded. | 5 mm disc with 3 hex pockets for the hub nuts. |
| `exit_carrier_v6` (.stl, .step) | 1 | v6 (Nov 4) | fixed parts (no plate) | assembly: Print front face down (the STL is in its place in the unit; turn it in the slicer). | None recorded. | V-grooves for the 2 side pins, slots for the 2 cross shafts, 4 nut pockets; pulley axle holes Ø12.45. |
| `exit_clamp_bar_left_v6` (.stl, .step) | 1 | v6 (Nov 4) | fixed parts (no plate) | assembly: Print front face down (in its place in the unit; turn it in the slicer). | None recorded. | Clamps the left side pin and the cross shafts' ends (2 x M3 x 10 flat head into nuts). |
| `exit_clamp_bar_right_v6` (.stl, .step) | 1 | v6 (Nov 4) | fixed parts (no plate) | assembly: Print front face down (in its place in the unit; turn it in the slicer). | None recorded. | See exit_clamp_bar_left_v6. |

## Electronics mounts

| File | Qty | Version | From | Print | Hand fixes on V0 | Notes |
|---|---:|---|---|---|---|---|
| `odrive_bracket_v6` (.stl, .step) | 1 | v6 (Nov 10) | Plate 40 | print: Lying on its back, supports off. 1 x M3 heat-set insert up into the front foot; an M3 nut in the rear foot's pocket; 4 M4 nuts in the posts. | None recorded. | Fixed place (3 keys in the base slots), the board about 2 mm further from the encoder magnet than v3. |
| `front_board_plate_v3` (.stl, .step) | 1 | v3, standoffs built in (Nov 9) | Plate 34 | print: Front face down, bosses up, no supports. 10 x M2.5 inserts at the boss tops, 2 x M3 up into the foot. | None recorded. | Holds the controller, CAN and regulator perfboards. It replaced the 4 mm plate and its 10 loose printed standoffs. |
| `wago_bracket_v2` (.stl, .step) | 1 | v2 (Nov 1) | Plate 18 | print: On its side (as laid). | None recorded. | 3 mm shelf with a root fillet and a pocket over the fuse stud; the lever nut stands on it on VHB tape, 2 cable ties through its slots once the wires are in. |
| `fan_duct_frame` (.stl, .step) | 1 | original (Oct 30) | Plate 9 | print: As laid. | At the end the 40 mm fan was taken out of it to make room for the fuse holder wires. | Holds the 40 mm fan against the battery-end piece's rear wall (4 x M3 x 25 flat head). |

## Rack mount

| File | Qty | Version | From | Print | Hand fixes on V0 | Notes |
|---|---:|---|---|---|---|---|
| `rack_mount_10lb_test` (.stl, .step) | 1 | Nov 24 (10 lb test) | Nov 24 rack mount, its plate 1 | print: No supports, as laid (PETG). | None recorded. | One printed U whose 4 pegs fill the 4 keyholes in the rear wall; 4 x M4 x 25 flat heads from behind into the nut bars; a 1 in hitch pin through its cheeks and a 3 x 3 in upright. For a 10 lb test only, pulling straight out or up. |
| `rack_mount_nut_bar_left` (.stl, .step) | 1 | Nov 24 (10 lb test) | Nov 24 rack mount, its plate 1 | print: As laid. 2 M4 nuts in its pockets. | None recorded. | Sits inside the rear wall behind the left pair of keyholes (holes 44 mm apart). |
| `rack_mount_nut_bar_right` (.stl, .step) | 1 | Nov 24 (10 lb test) | Nov 24 rack mount, its plate 1 | print: As laid. 2 M4 nuts in its pockets. | None recorded. | Behind the right pair of keyholes (holes 32 mm apart). |

## Battery pads (optional)

| File | Qty | Version | From | Print | Hand fixes on V0 | Notes |
|---|---:|---|---|---|---|---|
| `battery_hold_down_pad` (.stl, .step) | 2 | original (Oct 30) | Plate 10 | print: TPU 95A, 15-20 % gyroid; or cut from 1 mm EVA foam sheet. Print 2. | None recorded. | One under each of the 2 pack straps. (The plate file held both identical pads; one is shipped, quantity 2.) |
| `battery_separator_pad` (.stl, .step) | 1 | original (Oct 30) | Plate 10 | print: TPU 95A; or cut from 2 mm EVA foam sheet. | None recorded. | Between the two packs. |
| `battery_front_pad` (.stl, .step) | 1 | original (Oct 30) | Plate 10 | print: TPU 95A; or cut from 2 mm adhesive EVA foam. | None recorded. | Inside the right cover's front wall, over the packs' end faces. |

## Tools

| File | Qty | Version | From | Print | Hand fixes on V0 | Notes |
|---|---:|---|---|---|---|---|
| `tools/tool_drill_template_L3b` (.stl, .step) | 1 | L3b (Nov 21) | Plate 44 | print: Top face down. | None recorded. | Slides over the rail's left end and guides the drill for the left holder's 2 base holes. |
| `tools/tool_magnet_centring_cap` (.stl, .step) | 1 | Nov 1 | Plate 18 | print: As laid. | None recorded. | Slips over the 27T gear hub's round boss and holds the encoder magnet on the shaft's centre while the glue sets. |
