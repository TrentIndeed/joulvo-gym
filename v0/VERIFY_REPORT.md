# Verify report: V0 release package

Built 2026-11-27; released 2026-11-28 after the maker's review. Files added 2026-11-30 on the maker's word: see [Additions, November 30, 2026](#additions-november-30-2026) at the end. Files added 2026-11-30 on the maker's word: see [Additions, November 30, 2026](#additions-november-30-2026) at the end. Files added 2026-11-30 on the maker's word: see [Additions, November 30, 2026](#additions-november-30-2026) at the end.

> V0 is not recommended to build. Nothing here is load-tested; every rating is a design estimate. These checks are about the files (geometry, versions, privacy), not about strength.

## Summary

| Check | Result |
|---|---|
| Printed parts | 44 parts, 44 STL + 44 STEP |
| STL: one body, watertight, volume > 0 | 43 of 44 pass; 1 accepted with a reason (below) |
| STEP: reads back, one solid, valid | 44 of 44 |
| STEP volume within 0.5 % of its STL | 44 of 44 (largest 0.095 %) |
| Same shape in any orientation (area and principal moments within 1 %) | 44 of 44 |
| Every printed part in the build notes' final build present | yes (91 items checked) |
| No superseded version slipped in | yes (63 comparisons with older versions) |
| No vendor geometry | yes (provenance, one solid per STEP, no maker names in any STEP) |
| Privacy and wording scan | 146 files; see below |
| Problems left open | 0 |

## Findings and what was done

| Finding | Detail | Fix |
|---|---|---|
| STL headers | The source STLs had blank headers or "STL Exported by Open CASCADE Technology". | Every STL rewritten with its triangles unchanged and the header "Joulvo Gym V0 printed part: <name>". |
| STEP headers | The source STEPs carried the generic Open CASCADE file name, author and product names (no paths, no names). | FILE_NAME, FILE_DESCRIPTION and the product name replaced by the part's plain name; geometry untouched; each re-read as one valid solid. |
| side_right.stl not watertight | One non-manifold edge, 0.1 mm long, where two faces of the solid meet edge to edge. It is in the original CAD: the STEP is one valid solid, and re-tessellating it gives the same edge. | Accepted and documented (KNOWN_ISSUES.md section 9): the part was printed from this file, and fixing it would mean inventing geometry. |
| battery_hold_down_pad: 2 bodies | The plate file held both identical 10 x 39 x 1 mm pads (2 bodies; the STEP 2 solids). | One pad shipped (one body, one solid), quantity 2. |
| Bounding boxes differ between STL and STEP for 6 parts | side_left, cover_left_v2, cover_right_v2, front_board_plate_v3, wago_bracket_v2 and the hold-down pad are turned on the print bed, so their axis-aligned boxes differ from the STEP's, although the volumes match to 0.003 %. | The box comparison was replaced by orientation-independent checks: surface area and principal moments of inertia, each within 1 %. All parts pass. |
| BUILD.md, private and stale text from the build notes | Local paths, the app's install commands and its service and file names (with an old project name), a device address fragment, kit brand names from the maker's purchases, internal part codes in two steps, design notes carrying the metal build's load figures and codes, and a step naming a reprint (Plate 41) that was never printed. | Removed or rewritten: steps that belong to the software say it is not part of this release; brands and codes scrubbed; the metal design's notes dropped except plain instructions kept by hand. |
| BUILD.md, parts that changed after the notes | The notes still name board plate v2 with loose standoffs, ODrive bracket v3, the spring-latch rack mount, and the Teensy only. | The affected steps now name front_board_plate_v3, odrive_bracket_v6, the 10 lb test mount (its own steps), and the ESP32-S3 stand-in. |
| ODrive bus trips | The build notes give the planned trips (44.5 V over, 30 V under); the values saved on V0 for its bench tests were 43.5 V and 33 V. | BUILD.md (step 151) and WIRING.md give the saved values and name the planned ones; the drawing that showed only the planned values was left out of docs/fig. |
| Pictures from the maker's purchase records | The build notes keep small product pictures cropped from the maker's purchase records. | Never read or copied. Only the notes' own drawings and CAD renders were copied; their PNG metadata carries no text. |
| KNOWN_ISSUES.md, an unreleased V1 detail | A first draft named a V1 design change that is not public yet. | Removed. V1 is mentioned only as the design going forward and the stated plan for an electronics bay. |
| Privacy scan false positives | The connector name Nano-Fit matched the other-brands rule; lower-case version labels and the licence name matched the other-products rule; two words of the licence texts' own wording matched the keys rule; the plain part names now written into two STEP files (the ODrive bracket, the WAGO bracket) matched the makers' names; the bearing cheeks' v2 only moved their bolt holes, so their volume and area equal v1's. | Rules narrowed (the connector name, lower-case version labels, a part's own name); the version check also compares the principal moments of inertia, which tell the cheeks apart; licence texts left exactly as copied. |
| Product codes in links | Amazon product codes (ASINs) appear in BOM.md and bom.csv. | Allowed: each is inside a public product link taken from the project's parts lists. Every link was passed through a cleaner that drops tracking and affiliate parameters (none were present; Digi-Key's search terms are kept). No purchase numbers or dates, no prices paid and no pictures from the maker's purchase records anywhere. |
| BOM links, first pass | The first link cleaner dropped every query string, which emptied the two Digi-Key search links. | The cleaner now drops only tracking and affiliate parameters (utm_*, tag, ref, psc and the like). |

## Printed parts

STL extents in mm as the file lies (print pose or assembly). dV / dA / dI: STEP against STL, volume, surface area, largest principal moment of inertia, in %.

| File | Version | From | STL bodies | Watertight | STL extents (mm) | STEP solids | Valid | dV % | dA % | dI % | Notes |
|---|---|---|---:|---|---|---:|---|---:|---:|---:|---|
| `frame` | original (Oct 26) | Plate 1 | 1 | yes | 251.0 x 123.35 x 99.8 | 1 | yes | 0.002 | 0.001 | 0.002 |  |
| `side_left` | original (Oct 27) | Plate 2 | 1 | yes | 171.6 x 163.0 x 100.4 | 1 | yes | 0.0 | 0.001 | 0.001 |  |
| `side_right` | original (Oct 28) | Plate 3 | 1 | no | 144.5 x 169.5 x 99.8 | 1 | yes | 0.001 | 0.0 | 0.001 | STL not watertight |
| `top_tie` | original (Oct 30) | Plate 6 | 1 | yes | 103.0 x 38.0 x 10.0 | 1 | yes | 0.001 | 0.0 | 0.003 |  |
| `cover_left_v2` | v2 (Oct 31) | Plate 11 | 1 | yes | 202.1 x 117.72 x 96.5 | 1 | yes | 0.001 | 0.0 | 0.002 |  |
| `cover_right_v2` | v2 (Oct 31) | Plate 12 | 1 | yes | 208.0 x 169.5 x 96.5 | 1 | yes | 0.001 | 0.0 | 0.001 |  |
| `rear_io_panel_v3` | v3 (Nov 1) | Plate 21 | 1 | yes | 55.8 x 24.1 x 6.1 | 1 | yes | 0.002 | 0.001 | 0.003 |  |
| `screen_mount_left` | Nov 6 | Plate 31 / 32 | 1 | yes | 60.7 x 14.48 x 13.59 | 1 | yes | 0.0 | 0.0 | 0.001 |  |
| `screen_mount_right` | Nov 6 | Plate 31 / 32 | 1 | yes | 60.7 x 38.0 x 13.59 | 1 | yes | 0.0 | 0.0 | 0.0 |  |
| `drum_v4` | v4, rope maze (Nov 1) | Plate 18 | 1 | yes | 54.0 x 53.9 x 112.7 | 1 | yes | 0.011 | 0.005 | 0.023 |  |
| `rope_maze_plate` | Nov 1 | Plate 18 | 1 | yes | 53.6 x 53.25 x 7.0 | 1 | yes | 0.012 | 0.008 | 0.025 |  |
| `bearing_holder_left_v2` | v2 (Nov 1) | Plate 18 | 1 | yes | 53.0 x 40.0 x 63.0 | 1 | yes | 0.003 | 0.001 | 0.003 |  |
| `bearing_holder_right_v2` | v2 (Nov 1) | Plate 18 | 1 | yes | 53.0 x 40.0 x 63.0 | 1 | yes | 0.003 | 0.001 | 0.003 |  |
| `bearing_cheek_left_front_v2` | v2 (Nov 1) | Plate 18 | 1 | yes | 53.0 x 42.0 x 2.0 | 1 | yes | 0.003 | 0.002 | 0.001 |  |
| `bearing_cheek_left_rear_v2` | v2 (Nov 1) | Plate 18 | 1 | yes | 53.0 x 42.0 x 2.0 | 1 | yes | 0.003 | 0.002 | 0.001 |  |
| `bearing_cheek_right_front_v2` | v2 (Nov 1) | Plate 18 | 1 | yes | 53.0 x 42.0 x 2.0 | 1 | yes | 0.003 | 0.002 | 0.001 |  |
| `bearing_cheek_right_rear_v2` | v2 (Nov 1) | Plate 18 | 1 | yes | 53.0 x 42.0 x 2.0 | 1 | yes | 0.003 | 0.002 | 0.001 |  |
| `cheek_nut_keeper` | Nov 1 | Plate 18 | 1 | yes | 53.0 x 41.0 x 2.95 | 1 | yes | 0.004 | 0.003 | 0.02 |  |
| `drum_gear_27T` | 27T, captive nuts (Nov 7) | Plate 33 | 1 | yes | 65.89 x 65.98 x 7.0 | 1 | yes | 0.001 | 0.0 | 0.001 |  |
| `screw_gear_15T` | 15T, captive nuts (Nov 7) | Plate 33 | 1 | yes | 41.24 x 41.35 x 7.0 | 1 | yes | 0.001 | 0.0 | 0.0 |  |
| `screw_thrust_ring` | Nov 7 | Plate 33 | 1 | yes | 14.6 x 14.6 x 5.0 | 1 | yes | 0.01 | 0.006 | 0.021 |  |
| `gear_tie` | Nov 6 | Plate 29 / 32 | 1 | yes | 87.05 x 15.9 x 19.5 | 1 | yes | 0.001 | 0.001 | 0.004 |  |
| `screw_end_tower_v3` | v3 (Nov 6) | Plate 27 / 32 | 1 | yes | 67.0 x 39.0 x 33.85 | 1 | yes | 0.0 | 0.0 | 0.0 |  |
| `left_screw_end_holder_L1b` | L1b (Nov 21) | Plate 44 | 1 | yes | 30.55 x 33.0 x 69.0 | 1 | yes | 0.0 | 0.001 | 0.001 |  |
| `fixed_roller_bracket_v3` | v3 with rope guides (Nov 20) | Plate 43 | 1 | yes | 79.5 x 80.0 x 11.0 | 1 | yes | 0.018 | 0.003 | 0.011 |  |
| `traveller_frame_v4` | v4 with rope guides (Nov 20) | Plate 43 | 1 | yes | 51.78 x 32.4 x 48.6 | 1 | yes | 0.01 | 0.002 | 0.011 |  |
| `exit_bearing_housing_v3` | v3 (Nov 1) | Plate 22 | 1 | yes | 79.97 x 79.97 x 26.7 | 1 | yes | 0.017 | 0.001 | 0.015 |  |
| `exit_front_retainer_v3` | v3 (Nov 1) | Plate 21 | 1 | yes | 80.0 x 80.0 x 4.0 | 1 | yes | 0.022 | 0.01 | 0.017 |  |
| `exit_rear_retainer_v4` | v4 (Nov 2) | Plate 26 | 1 | yes | 45.0 x 45.0 x 5.0 | 1 | yes | 0.011 | 0.008 | 0.022 |  |
| `exit_carrier_v6` | v6 (Nov 4) | fixed parts (no plate) | 1 | yes | 51.44 x 50.2 x 71.0 | 1 | yes | 0.004 | 0.002 | 0.004 |  |
| `exit_clamp_bar_left_v6` | v6 (Nov 4) | fixed parts (no plate) | 1 | yes | 15.66 x 4.7 x 66.6 | 1 | yes | 0.001 | 0.0 | 0.001 |  |
| `exit_clamp_bar_right_v6` | v6 (Nov 4) | fixed parts (no plate) | 1 | yes | 15.66 x 4.7 x 66.6 | 1 | yes | 0.001 | 0.0 | 0.001 |  |
| `odrive_bracket_v6` | v6 (Nov 10) | Plate 40 | 1 | yes | 80.7 x 71.5 x 21.5 | 1 | yes | 0.001 | 0.001 | 0.003 |  |
| `front_board_plate_v3` | v3, standoffs built in (Nov 9) | Plate 34 | 1 | yes | 77.5 x 43.3 x 21.5 | 1 | yes | 0.0 | 0.0 | 0.0 |  |
| `wago_bracket_v2` | v2 (Nov 1) | Plate 18 | 1 | yes | 48.03 x 24.96 x 17.2 | 1 | yes | 0.001 | 0.0 | 0.001 |  |
| `fan_duct_frame` | original (Oct 30) | Plate 9 | 1 | yes | 40.0 x 40.0 x 11.3 | 1 | yes | 0.095 | 0.016 | 0.074 |  |
| `rack_mount_10lb_test` | Nov 24 (10 lb test) | Nov 24 rack mount, its plate 1 | 1 | yes | 110.0 x 91.3 x 72.0 | 1 | yes | 0.001 | 0.0 | 0.002 |  |
| `rack_mount_nut_bar_left` | Nov 24 (10 lb test) | Nov 24 rack mount, its plate 1 | 1 | yes | 20.6 x 66.8 x 5.2 | 1 | yes | 0.0 | 0.0 | 0.0 |  |
| `rack_mount_nut_bar_right` | Nov 24 (10 lb test) | Nov 24 rack mount, its plate 1 | 1 | yes | 19.8 x 66.6 x 5.2 | 1 | yes | 0.0 | 0.0 | 0.0 |  |
| `battery_hold_down_pad` | original (Oct 30) | Plate 10 | 1 | yes | 10.0 x 39.0 x 1.0 | 1 | yes | 0.0 | 0.0 | 0.0 | one of 2 identical bodies in the plate file |
| `battery_separator_pad` | original (Oct 30) | Plate 10 | 1 | yes | 141.0 x 43.0 x 2.0 | 1 | yes | 0.0 | 0.0 | 0.0 |  |
| `battery_front_pad` | original (Oct 30) | Plate 10 | 1 | yes | 62.01 x 37.01 x 1.5 | 1 | yes | 0.0 | 0.0 | 0.0 |  |
| `tools/tool_drill_template_L3b` | L3b (Nov 21) | Plate 44 | 1 | yes | 24.0 x 31.0 x 9.0 | 1 | yes | 0.003 | 0.0 | 0.003 |  |
| `tools/tool_magnet_centring_cap` | Nov 1 | Plate 18 | 1 | yes | 18.0 x 18.0 x 7.5 | 1 | yes | 0.011 | 0.006 | 0.022 |  |

Accepted, with the reason:

- `side_right`: STL not watertight. one non-manifold edge, 0.1 mm long, where two faces of the solid meet edge to edge; it is in the original CAD (the STEP re-tessellated has it too, and the STEP is one valid solid). The part was printed from this file. Left as it is: no geometry invented.

## Every printed part of the final build is present

Each printed part named on a step of the build notes, and each printed part of the notes' as-printed model, mapped to its shipped file or to the reason it is not shipped.

| In the build notes | Shipped as | OK |
|---|---|---|
| 2 screen mounts: they bolt to the screen's 4 spacers | screen_mount_left, screen_mount_right | yes |
| Battery front pad | battery_front_pad | yes |
| Battery hold-down pad | battery_hold_down_pad | yes |
| Battery separator pad | battery_separator_pad | yes |
| Bearing cheek left front, version 2 (bolt holes level with the bearing) | bearing_cheek_left_front_v2 | yes |
| Bearing cheek left rear, version 2 (bolt holes level with the bearing) | bearing_cheek_left_rear_v2 | yes |
| Bearing cheek right front, version 2 (bolt holes level with the bearing) | bearing_cheek_right_front_v2 | yes |
| Bearing cheek right rear, version 2 (bolt holes level with the bearing) | bearing_cheek_right_rear_v2 | yes |
| Bearing holder left, version 2 (Ø28.45 seat, bolts level with the bearing) | bearing_holder_left_v2 | yes |
| Bearing holder right, version 2 (Ø28.45 seat, bolts level with the bearing) | bearing_holder_right_v2 | yes |
| Clamp bar +x (exit version 6) | exit_clamp_bar_right_v6 | yes |
| Clamp bar -x (exit version 6) | exit_clamp_bar_left_v6 | yes |
| Cover left, version 2 | cover_left_v2 | yes |
| Cover right, version 2 | cover_right_v2 | yes |
| Drill template (L3b) | tools/tool_drill_template_L3b | yes |
| Drum gear 27T, big teeth, 4 nut pockets | drum_gear_27T | yes |
| Drum, version 4 (rope maze) | drum_v4 | yes |
| Exit bearing housing, version 3 (seats Ø68.8) | exit_bearing_housing_v3 | yes |
| Exit carrier, version 6 (V-grooves, cross-shaft slots, 4 nut pockets) | exit_carrier_v6 | yes |
| Fan duct frame | fan_duct_frame | yes |
| Finger bar, version 2 (9 mm wide, screw pockets closed) | replaced by the Nov 24 rack mount | yes |
| Fixed roller bracket (square frame) with rope guides (volcanoes) | fixed_roller_bracket_v3 | yes |
| Frame | frame | yes |
| Front board plate, version 2 (Teensy holes) | front_board_plate_v3 | yes |
| Front outer-race retainer, version 3 (4 mm, countersinks fully in it) | exit_front_retainer_v3 | yes |
| Gear tie | gear_tie | yes |
| Latch slider, version 2 (thicker) | replaced by the Nov 24 rack mount | yes |
| Left screw-end holder (L1b): it replaces the far-end stand | left_screw_end_holder_L1b | yes |
| Nut keeper | cheek_nut_keeper | yes |
| ODrive bracket, version 3 (posts thicker, nut pockets closed) | odrive_bracket_v6 | yes |
| QR mating plate | replaced by the Nov 24 rack mount | yes |
| QR rack cheek left | replaced by the Nov 24 rack mount | yes |
| QR rack cheek right | replaced by the Nov 24 rack mount | yes |
| Rear I/O panel, version 3 (one solid piece behind, switch nut seat) | rear_io_panel_v3 | yes |
| Rear inner-race retainer, version 4 (the 3 hub nuts in pockets in its back face) | exit_rear_retainer_v4 | yes |
| Rope maze plate (6 × M3 × 10) | rope_maze_plate | yes |
| Screw end tower, version 3 (tight bearing seat with a lip) | screw_end_tower_v3 | yes |
| Screw gear 15T, big teeth, 4 nut pockets | screw_gear_15T | yes |
| Service lid, version 2 (2.6 mm where there is room) | replaced by the Nov 24 rack mount | yes |
| Side left | side_left | yes |
| Side right | side_right | yes |
| Standoff CAN | built into front_board_plate_v3 | yes |
| Standoff Teensy | built into front_board_plate_v3 | yes |
| Standoff regulator | built into front_board_plate_v3 | yes |
| Thrust ring for the screw, in place of the inner bearing | screw_thrust_ring | yes |
| Top tie | top_tie | yes |
| Traveller frame with rope guides (volcanoes) | traveller_frame_v4 | yes |
| Trigger link, version 2 (solid, 2.7 mm) | replaced by the Nov 24 rack mount | yes |
| WAGO bracket, version 2 (3 mm shelf) | wago_bracket_v2 | yes |
| model: frame | frame | yes |
| model: motor-end piece | side_left | yes |
| model: battery-end piece | side_right | yes |
| model: top tie | top_tie | yes |
| model: left cover | cover_left_v2 | yes |
| model: right cover | cover_right_v2 | yes |
| model: rear I/O panel | rear_io_panel_v3 | yes |
| model: screen frame (replaced by the 2 screen mounts) | screen_mount_left + screen_mount_right | yes |
| model: drum | drum_v4 | yes |
| model: drum rope clamp (the maze plate) | rope_maze_plate | yes |
| model: bearing holder left | bearing_holder_left_v2 | yes |
| model: bearing holder right | bearing_holder_right_v2 | yes |
| model: bearing cheek left front | bearing_cheek_left_front_v2 | yes |
| model: bearing cheek left rear | bearing_cheek_left_rear_v2 | yes |
| model: bearing cheek right front | bearing_cheek_right_front_v2 | yes |
| model: bearing cheek right rear | bearing_cheek_right_rear_v2 | yes |
| model: cheek nut keepers | cheek_nut_keeper | yes |
| model: drum gear | drum_gear_27T | yes |
| model: screw gear | screw_gear_15T | yes |
| model: inner thrust bearing (replaced by the printed thrust ring) | screw_thrust_ring | yes |
| model: gear tie | gear_tie | yes |
| model: screw end tower | screw_end_tower_v3 | yes |
| model: far-end screw stand (replaced by the left holder L1b) | left_screw_end_holder_L1b | yes |
| model: fixed roller bracket | fixed_roller_bracket_v3 | yes |
| model: traveller frame | traveller_frame_v4 | yes |
| model: exit bearing housing | exit_bearing_housing_v3 | yes |
| model: exit front retainer | exit_front_retainer_v3 | yes |
| model: exit rear retainer | exit_rear_retainer_v4 | yes |
| model: exit carrier | exit_carrier_v6 | yes |
| model: exit rail cap left (now a clamp bar) | exit_clamp_bar_left_v6 | yes |
| model: exit rail cap right (now a clamp bar) | exit_clamp_bar_right_v6 | yes |
| model: ODrive bracket (notes: v3) | odrive_bracket_v6 | yes |
| model: front board plate (notes: v2) | front_board_plate_v3 | yes |
| model: WAGO bracket | wago_bracket_v2 | yes |
| model: fan duct frame | fan_duct_frame | yes |
| model: battery hold-down pads | battery_hold_down_pad | yes |
| model: battery separator pad | battery_separator_pad | yes |
| model: battery front pad | battery_front_pad | yes |
| model: the 10 printed board standoffs | built into front_board_plate_v3 | yes |
| model: spring-latch rack mount stand-ins (mating plate, 2 rack cheeks, latch slider, trigger link, finger bar, service lid) | replaced by rack_mount_10lb_test + 2 nut bars (Nov 24) | yes |
| model: magnet centring cap (step 89) | tools/tool_magnet_centring_cap | yes |
| model: drill template L3b (step 73) | tools/tool_drill_template_L3b | yes |

## No superseded version

Each shipped part against every older version of the same part (and the drawn-but-unprinted newer ones). "differs" means the volume, the surface area or a principal moment of inertia differs by 0.01 % or more.

| Shipped | Older version | dV % | dA % | dI % | Result |
|---|---|---:|---:|---:|---|
| `drum_v4` | Plate1: drum.stl | 1.584 | 1.49 | 2.515 | differs |
| `drum_v4` | Plate8: drum_bore_12.4.stl | 0.893 | 1.231 | 2.045 | differs |
| `drum_v4` | Plate17: drum_v3.stl | 0.693 | 1.335 | 1.595 | differs |
| `rope_maze_plate` | Plate6: rope_clamp.stl | 35.425 | 14.856 | 27.032 | differs |
| `bearing_holder_left_v2` | Plate1: cartridge_left.stl | 0.505 | 0.74 | 0.851 | differs |
| `bearing_holder_right_v2` | Plate1: cartridge_right.stl | 0.505 | 0.74 | 0.851 | differs |
| `bearing_cheek_left_front_v2` | Plate9: bearing_cheek_left_front.stl | 0.008 | 0.007 | 0.438 | differs |
| `bearing_cheek_left_rear_v2` | Plate9: bearing_cheek_left_rear.stl | 0.008 | 0.007 | 0.438 | differs |
| `bearing_cheek_right_front_v2` | Plate9: bearing_cheek_right_front.stl | 0.008 | 0.007 | 0.438 | differs |
| `bearing_cheek_right_rear_v2` | Plate9: bearing_cheek_right_rear.stl | 0.008 | 0.007 | 0.439 | differs |
| `drum_gear_27T` | Plate6: drum_gear_81T.stl | 32.423 | 19.467 | 50.255 | differs |
| `drum_gear_27T` | Plate14: drum_gear_81T_v2.stl | 31.962 | 19.359 | 50.185 | differs |
| `drum_gear_27T` | Plate18: drum_gear_81T_v3.stl | 26.307 | 18.832 | 46.19 | differs |
| `drum_gear_27T` | Plate27: drum_gear_27T.stl | 15.291 | 13.461 | 25.902 | differs |
| `drum_gear_27T` | Plate28: drum_gear_27T_clamp.stl | 17.973 | 12.955 | 11.208 | differs |
| `screw_gear_15T` | Plate6: screw_gear_45T.stl | 2.613 | 5.204 | 9.991 | differs |
| `screw_gear_15T` | Plate14: screw_gear_45T_v2.stl | 1.822 | 5.256 | 10.066 | differs |
| `screw_gear_15T` | Plate27: screw_gear_15T.stl | 6.596 | 5.09 | 3.29 | differs |
| `screw_gear_15T` | Plate28: screw_gear_15T_clamp.stl | 46.846 | 21.083 | 42.127 | differs |
| `screw_end_tower_v3` | Plate6: screw_end_tower.stl | 0.802 | 0.728 | 1.465 | differs |
| `screw_end_tower_v3` | Plate19: screw_end_tower_v2.stl | 0.045 | 0.677 | 0.113 | differs |
| `left_screw_end_holder_L1b` | Plate6: screw_stand_far_end.stl | 42.831 | 29.639 | 69.511 | differs |
| `left_screw_end_holder_L1b` | Plate19: screw_stand_far_end_v2.stl | 42.657 | 30.408 | 69.619 | differs |
| `left_screw_end_holder_L1b` | Plate21: screw_stand_far_end_v3.stl | 40.81 | 29.746 | 67.196 | differs |
| `left_screw_end_holder_L1b` | Plate27: screw_stand_far_end_v4.stl | 41.052 | 29.49 | 67.613 | differs |
| `left_screw_end_holder_L1b` | Plate42: L1_left_screw_end_holder.stl | 5.285 | 2.943 | 22.21 | differs |
| `left_screw_end_holder_L1b` | Plate43: T1_left_tie.stl | 43.495 | 15.894 | 73.576 | differs |
| `left_screw_end_holder_L1b` | Plate44b: L1b_v2_left_screw_end_holder.stl | 1.051 | 1.978 | 2.065 | differs |
| `fixed_roller_bracket_v3` | Plate6: fixed_roller_bracket.stl | 1.105 | 1.14 | 1.95 | differs |
| `fixed_roller_bracket_v3` | Plate19: fixed_roller_bracket_v2.stl | 0.191 | 0.319 | 0.038 | differs |
| `fixed_roller_bracket_v3` | Plate43c: Fixed_roller_bracket_v4b_closed_slits_volcano.stl | 0.667 | 0.5 | 0.155 | differs |
| `traveller_frame_v4` | Plate6: traveller_frame.stl | 25.03 | 18.554 | 39.846 | differs |
| `traveller_frame_v4` | Plate13: traveller_frame_v2.stl | 4.761 | 4.002 | 3.986 | differs |
| `traveller_frame_v4` | Plate15: traveller_frame_v2.stl | 4.761 | 4.002 | 3.986 | differs |
| `traveller_frame_v4` | Plate18: traveller_frame_v3.stl | 1.962 | 0.429 | 0.596 | differs |
| `traveller_frame_v4` | Plate43b: Traveller_frame_v5b_closed_slits_volcano.stl | 3.958 | 5.021 | 2.352 | differs |
| `traveller_frame_v4` | Plate43c: Traveller_frame_v5c_closed_slits_volcano_lane.stl | 3.898 | 4.922 | 2.313 | differs |
| `exit_bearing_housing_v3` | Plate7: exit_bearing_housing.stl | 3.207 | 0.658 | 3.107 | differs |
| `exit_bearing_housing_v3` | Plate20: exit_bearing_housing_v2.stl | 1.354 | 0.022 | 1.327 | differs |
| `exit_front_retainer_v3` | Plate7: front_outer_race_retainer.stl | 70.947 | 23.315 | 71.614 | differs |
| `exit_rear_retainer_v4` | Plate7: rear_inner_race_retainer.stl | 60.072 | 21.556 | 60.584 | differs |
| `exit_rear_retainer_v4` | Plate21: rear_inner_race_retainer_v3.stl | 0.559 | 0.117 | 0.587 | differs |
| `exit_carrier_v6` | Plate7: exit_carrier.stl | 10.752 | 10.313 | 25.862 | differs |
| `exit_carrier_v6` | Plate20: exit_carrier_v2.stl | 9.636 | 9.256 | 22.047 | differs |
| `exit_carrier_v6` | Plate26: exit_carrier_v3.stl | 6.239 | 7.046 | 15.396 | differs |
| `exit_carrier_v6` | fix script output: Exit_carrier_v4.stl | 2.652 | 0.307 | 14.985 | differs |
| `exit_carrier_v6` | fix script output: Exit_carrier_v5.stl | 8.239 | 5.456 | 17.941 | differs |
| `exit_clamp_bar_left_v6` | Plate7: rail_cap_minus_x.stl | 78.888 | 46.65 | 91.299 | differs |
| `exit_clamp_bar_left_v6` | Plate20: rail_cap_minus_x_v2.stl | 7.313 | 7.994 | 39.594 | differs |
| `exit_clamp_bar_left_v6` | Plate26: rail_cap_minus_x_v3.stl | 31.083 | 22.351 | 46.724 | differs |
| `exit_clamp_bar_right_v6` | Plate7: rail_cap_plus_x.stl | 78.888 | 46.65 | 91.299 | differs |
| `exit_clamp_bar_right_v6` | Plate20: rail_cap_plus_x_v2.stl | 7.316 | 8.0 | 39.599 | differs |
| `exit_clamp_bar_right_v6` | Plate26: rail_cap_plus_x_v3.stl | 31.083 | 22.351 | 46.723 | differs |
| `cover_left_v2` | Plate4: cover_left.stl | 1.597 | 0.73 | 2.806 | differs |
| `cover_right_v2` | Plate5: cover_right.stl | 0.044 | 0.049 | 0.436 | differs |
| `screen_mount_left` | Plate9: screen_retaining_frame.stl | 78.582 | 109.433 | 2465.092 | differs |
| `odrive_bracket_v6` | Plate19: ODrive_bracket_v2.stl | 46.62 | 21.529 | 51.608 | differs |
| `odrive_bracket_v6` | Plate21: ODrive_bracket_v3.stl | 35.219 | 19.565 | 39.158 | differs |
| `odrive_bracket_v6` | Plate35: ODrive_bracket_v4.stl | 35.823 | 20.321 | 38.591 | differs |
| `odrive_bracket_v6` | Plate36: ODrive_bracket_v5.stl | 15.486 | 9.148 | 22.026 | differs |
| `front_board_plate_v3` | Plate15: front_board_plate.stl | 50.566 | 34.787 | 65.136 | differs |
| `rear_io_panel_v3` | Plate9: rear_IO_panel.stl | 18.246 | 2.854 | 21.897 | differs |
| `side_right` | Plate41: side_right_v2.stl | 0.216 | 0.44 | 1.505 | differs |

Versions printed for V0 and left out (each replaced by the part named):

- drum (Plate 1, Ø12.1 bore), drum bore 12.4 (Plate 8), drum v3 (Plate 17): replaced by drum_v4
- rope clamp ring (Plate 6): replaced by rope_maze_plate
- bearing holders / cartridges v1 (Plate 1): replaced by bearing_holder_*_v2
- bearing cheeks v1 (Plate 9): replaced by bearing_cheek_*_v2
- 81T / 45T gears v1 (Plate 6), v2 (Plate 14), 81T v3 (Plate 18), big-teeth 27T/15T (Plate 27), clamp gears (Plate 28 / 32): replaced by drum_gear_27T, screw_gear_15T (Plate 33)
- screw end tower v1 (Plate 6), v2 (Plate 19): replaced by screw_end_tower_v3
- far-end screw stand v1-v4 (Plates 6, 19, 21, 27) and the Plate 43 left tie: replaced by left_screw_end_holder_L1b
- fixed roller bracket v1 (Plate 6), v2 (Plate 19): replaced by fixed_roller_bracket_v3
- traveller frame v1 (Plate 6), v2 (Plates 13, 15), v3 (Plate 18): replaced by traveller_frame_v4
- exit housing v1 (Plate 7), v2 (Plate 20): replaced by exit_bearing_housing_v3
- exit front retainer v1 (Plate 7): replaced by exit_front_retainer_v3
- exit rear retainer v1 (Plate 7), v3 (Plate 21): replaced by exit_rear_retainer_v4
- exit carrier v1 (Plate 7), v2 (Plate 20), v3 (Plate 26), v4, v5: replaced by exit_carrier_v6
- rail caps v1 (Plate 7), v2 (Plate 20), v3 (Plate 26): replaced by exit_clamp_bar_left_v6 / _right_v6
- cover left v1 (Plate 4), cover right v1 (Plate 5): replaced by cover_left_v2, cover_right_v2
- screen retaining frame (Plate 9): replaced by screen_mount_left / _right
- ODrive bracket v1 (Plate 9), v2 (Plate 19), v3 (Plate 21), v4 (Plate 35), v5 (Plates 36-39): replaced by odrive_bracket_v6
- front board plate v1 (Plate 9), v2 (Plate 15) and its 10 printed standoffs (Plate 9): replaced by front_board_plate_v3
- WAGO bracket v1 (Plate 9): replaced by wago_bracket_v2
- rear I/O panel v1-v2 (Plate 9): replaced by rear_io_panel_v3
- spring-latch rack mount stand-ins: mating plate, 2 rack cheeks (Plate 8), latch slider and trigger link v1-v2 (Plates 8, 15), finger bar and service lid v1-v2 (Plates 8, 19): replaced by rack_mount_10lb_test + 2 nut bars (Nov 24)

Drawn for V0 but never printed (left out):

- side_right_v2 (Plate 41): the pack strap 7 mm higher for the taller pack lead end; the owner chose not to reprint it
- Plate 42 parts (rope guides G1/G2, left end L1-L4): superseded by Plate 43 before printing
- Plate 43b and Plate 43c frames: 43b touched the rope; 43c was an optional fallback
- L1b v2 (Plate 44b): the left holder with the flat modelled in; the printed L1b was filed by hand instead
- screen-side end piece without the latch (Nov 24 rack mount, its plate 2): optional reprint of side_left; not known to be printed
- right side v3 and the wire cover over the drum (Nov 26): dropped when V0 was stopped

## No vendor geometry

Every shipped STEP is one solid made for V0, taken from the V0 print files or the V0 fix scripts' outputs; none comes from a maker's CAD folder, and no file "with the hub" or "with screws" (which include bought parts) was used. The STEP text was searched for makers' names (goBILDA, ODrive, Noctua, Blue Sea, Littelfuse, Amass, Waveshare, Raspberry Pi, Teensy, Pololu, Thunder Power, JBD, WAGO, Molex, Same Sky, HIWIN, uxcell, Ruland, McMaster, APS, "supplier", "vendor"): none found. The bought parts are listed in BOM.md, and VENDOR_CAD.md says where each maker publishes its own CAD.

## Privacy and wording scan

Every file in the folder (146 files): Markdown, CSV, JSON and SVG text and the whole text of every STEP; the 80-byte header of every STL; the text chunks of every PNG; every file name. Searched for: the maker's name, email addresses, street addresses, phone numbers, store purchase numbers and purchase wording, product codes and pictures from purchase records, local paths, tokens and keys, the names of software assistants and their makers, the project's earlier names, any mention of the maker's other products, other companies' product names, device addresses, network addresses and names, internal part codes, and prices.

| Rule | File | Hits | Verdict |
|---|---|---:|---|
| store product code | BOM.md | 26 | allowed: inside public product links from the project's parts lists |
| store product code | bom.csv | 26 | allowed: inside public product links from the project's parts lists |
| access keys | LICENSES/CERN-OHL-S-2.0.txt | 1 | allowed: the licence text's own wording, copied unchanged |
| access keys | LICENSES/GPL-3.0.txt | 1 | allowed: the licence text's own wording, copied unchanged |

## Not checked

- Strength of any kind. Every printed part was a fit test; nothing is load-tested.
- That each STL prints well in a given slicer (they are the files V0 was printed from).
- Whether each product link still points to the same product (listings change).

## Additions, November 30, 2026

Added on the maker's word (November 30, 2026): the full assembly STEP, a DXF section of every printed part, the print-plate files that can be shared, the firmware and the Pi app V0 ran, and the two build-alongs as downloads. The checks above are unchanged; these are the checks on the new files.

| Check | Result |
|---|---|
| Full assembly STEP (`assembly/V0_full_assembly.step`, 22.4 MB) | Re-read with OCP's STEP reader, names and colours kept: 91 solids, all valid. 44 printed parts from the shipped per-part STEP files (the cheek nut keeper and the battery hold-down pad twice, placed as the CAD model places them) and 47 plain stand-ins for the bought parts at the CAD model's places (November 30: a cylinder with its bore for each round part, a box for the rest; each part on its own, where the first version drew one box round a group). No maker geometry. File name and description in the header replaced by the plain name. Picture: `assembly/V0_full_assembly.png`, drawn from the file as re-read. |
| DXF sections (`printed-parts/dxf/`) | 63 files: one main section for each of the 44 printed parts and a cross section for 19 that are not flat plates. Each re-read with ezdxf: audit 0 errors, units mm, only the layers OUTLINE and HOLES; 2,624 lines, 119 circles, 66 arcs, 92 splines in all. Contact sheet drawn from the files and checked by eye. No user name or path in any header. |
| Print plates (`print-plates/`) | 45 plate files (35.8 MB). 27 are byte-for-byte copies of the maker's files (sha256 equal). 18 (Plates 1-6, 8, 9, 15, 18, 23, 33, 37-40, 43 and the Nov 24 rack mount's file) held the slicer account's user number in one line of `3D/3dmodel.model`; their copies have only that line removed, on the owner's word. Each of the 18 was repacked with every other entry raw-identical (same order, names, flags, compression, CRC and compressed bytes), its model file parses as XML and differs from the original by that one line only, every entry tests good, and the number appears nowhere in the copy (any entry, ASCII or UTF-16, PNG text chunks). The originals were not touched. No other private item in any plate file (configs, model metadata, thumbnails). |
| Firmware (`firmware/`) | 27 files from the firmware as last flashed on V0 (0.4.2, the 20 lb bench build, environment `v0_bench_esp32s3`); `src/`, `include/`, `test/` byte-identical apart from one comment (below). `platformio.ini`: the ESP32-S3 environment's local library folder replaced by the same ArduinoJson version (7.4.2) from the PlatformIO registry; build flags unchanged. Native tests pass (195 + 209 + 512 + 4,303 + 13,051 checks, 4,050 cross-profile vectors). Not built with PlatformIO here (it would download ArduinoJson). The USB-CAN adapter is not included. Prebuilt image `firmware/prebuilt/joulvo_v0_bench_esp32s3_20lb_0.4.2_merged_0x0.bin` (376,608 bytes, flash at 0x0): the image flashed on V0 (version string `0.4.2-v0-bench-20lb-letgo`; its application equals that build's `firmware.bin`), with six file-path strings that named the build PC's user folder replaced by same-length text and the checksum and SHA-256 recomputed; esptool's image_info reads checksum and hash valid; 74 bytes differ, all in those strings, the checksum and the hash. Library licences in `prebuilt/NOTICES.md` and `prebuilt/licenses/`. |
| Pi app (`pi-app/`) | 56 files: `server/` and `web/` as deployed on V0's Raspberry Pi with its Nov 26-27 changes (20 lb test limit, the Find zero pull setting, the heartbeat fix, the fault message), the `deploy/` files V0 used (installer, service, settings example, kiosk script, udev rule) and two setup docs. A research comparison page was left out (its two links removed). 87 Python and 14 JavaScript tests pass. |
| Build-alongs (`build-along/`) | Two zips, each one folder that opens offline from `index.html`: electronics 34.2 MB (218 steps), breadboard 24.5 MB (117 steps), from the Nov 24 builds; each rebuilds byte-identical. Removed: the pictures cropped from purchase records and the code that drew them, two links to private pages, the web-font link, unused clips, a seller's listing diagram. The BMS's Bluetooth address and item number, on its label in 4 clips and 2 posters and read out in 2 voice lines, were blanked and silenced. Tested in headless Chromium from the unzipped copies over file://: every step opened, each step's audio and length matched, 32 audio samples and all 28 clips played on each page, 0 console errors, 0 failed requests, 0 requests outside the folder, no sideways scroll at phone width. |
| Wording | Three notes in the code said the training models are independent of another company's product, by name: the name was dropped and the meaning kept (two comments and one line of page text; no behaviour changes). |
| Docs | `BUILD.md` (4 steps) and `KNOWN_ISSUES.md` point at the firmware and the app instead of saying they are not released; `WIRING.md` notes that the bench firmware does not read the stop input; `README.md`, `LICENSES.md` and `printed-parts/README.md` list the new folders. |

### Privacy and wording scan of the whole folder

Every file in `v0/` and every member of every ZIP and 3MF in it: text and code whole, DXF and STEP whole, STL headers, PNG text chunks, JPEG and WEBP metadata, file names. Same rules as above, plus IP and MAC addresses, network names, host names, device serial numbers, ssh keys and code paths.

| Rule | File | Hits | Verdict |
|---|---|---:|---|
| AI wording | build-along | 42 | false positive: letters inside the base64 data of the embedded CAD renders |
| ASIN | BOM.md | 26 | allowed: inside public product links, as on Nov 28 |
| ASIN | bom.csv | 26 | allowed: inside public product links, as on Nov 28 |
| IP address | VERIFY_REPORT.md | 2 | false positive: this report quoting the two hits above |
| IP address | pi-app | 21 | allowed: 127.0.0.1 and 0.0.0.0, the app's own listen addresses; no device's address |
| IP address | print-plates | 78 | false positive: the slicer's version number |
| Wi-Fi / network name | build-along | 9 | false positive: letters inside the base64 data of the embedded CAD renders |
| local path | firmware | 6 | allowed: framework file paths in the prebuilt image, the user folder replaced by "builder" |
| next product | build-along | 1 | false positive: letters inside the base64 data of the embedded CAD renders |
| old name | firmware | 35 | allowed: code identifiers (the C++ namespace, build flags) that would change behaviour if renamed |
| old name | manifest.json | 3 | allowed: the Pi app's deploy file names, listed in the manifest |
| old name | pi-app | 94 | allowed: code identifiers (service name, settings names, a storage key) that would change behaviour if renamed |
| old name | top-level docs | 14 | allowed: the reserved-name text and the "formerly" notes |
| other brands named | VERIFY_REPORT.md | 1 | false positive: this report quoting the hit above |
| other brands named | pi-app | 1 | false positive: the nano text editor |
| owner name | assembly | 1 | allowed: the repository's own address |
| owner name | top-level docs | 5 | allowed: the public copyright line |
| phone number | print-plates | 1 | false positive: numbers in a part's placement in a model file |
| prices | VERIFY_REPORT.md | 3 | false positive: this report quoting the hits above |
| prices | firmware | 2 | false positive: bytes of machine code read as text |
| prices | pi-app | 3 | false positive: `$0`, `$1`, `$2` in shell and JavaScript |
| prices | printed-parts | 63 | false positive: DXF header variable names |
| ssh | VERIFY_REPORT.md | 1 | false positive: this report quoting the hit above |
| ssh | pi-app | 2 | allowed: a port-forward example with placeholders, no host or user |
| street address | firmware | 2 | allowed: the Free Software Foundation's address in the LGPL text |
| token or key | LICENSES | 2 | allowed: the licence texts' own wording |
| token or key | VERIFY_REPORT.md | 2 | false positive: this report quoting the hits above |
| token or key | build-along | 5 | false positive: letters inside the base64 data of the CAD renders embedded in the page |
| token or key | firmware | 1 | allowed: an error-code name inside the firmware image's libraries |
| token or key | pi-app | 97 | allowed: the app's pairing-key feature (names, wording, a password field, a browser flag); no key or token value in any file |
| unscanned | print-plates | 45 | read by eye: the package relationship lists inside each 3MF (`_rels/.rels`), nothing private |

Notes:

- The ODrive endpoint list in `firmware/test/fixtures/` is ODrive's own published file (its source is in `SOURCES.md` beside it); only the tests use it.
- JBD's own 10S wiring drawing is shown in the build-alongs' BMS steps; it is not covered by these licences (LICENSES.md).
- Strength is still not checked: nothing here is load-tested, and neither the firmware nor the app is commissioned for general use.
