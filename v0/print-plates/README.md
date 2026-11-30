# V0 print plates

> **Not recommended to build.** Every printed part of V0 was a fit test, printed to check that the parts go together. Nothing here is load-tested; every rating is a design estimate.

These are the maker's own print-plate files from the V0 build, copied unchanged, byte for byte, as they were set up for printing V0 on a Bambu Lab P2S (0.4 mm nozzle). 27 of the build's 44 plate files are here. The other 17, and the rack mount's plate file, are left out because they hold account data (see the end of this page).

Two kinds of file:

- **Project** (8 files): a Bambu Studio project with the printer, filament and print settings saved in it: Bambu Lab P2S 0.4 nozzle, Generic PETG, 0.20 mm Standard, 15 % infill, 2 walls, and supports on or off as saved. A few objects carry their own 0.12 mm layer height.
- **Plain** (19 files): a plain 3MF plate, the parts laid flat on their print faces and arranged, with no slicer settings. V0 printed these on the same printer with the same settings (0.20 mm layers, 15 % infill), supports where [../printed-parts/README.md](../printed-parts/README.md) says.

Open them in Bambu Studio. Other slicers may import the geometry only. Object names inside the files are the names used while V0 was built; the tables give the release's part name where it differs.

## Print V0 as it ended

A builder printing V0 as it ended needs only the final version of each part. Some plates also hold older versions: delete those objects in the slicer before slicing.

**From these plates:**

| Plate file | Print | Delete before slicing |
|---|---|---|
| `Plate11_cover_left_v2.3mf` | `cover_left_v2` | nothing |
| `Plate12_cover_right_v2.3mf` | `cover_right_v2` | nothing |
| `Plate16_wago_bracket_v2.3mf` | `power_junction_bracket_v2` (= `wago_bracket_v2`) | nothing |
| `Plate21_weak_parts_v3.3mf` | `front_outer_race_retainer_v3` (= `exit_front_retainer_v3`), `rear_IO_panel_v3` (= `rear_io_panel_v3`, supports under its tabs and port frame) | `ODrive_bracket_v3`, `rear_inner_race_retainer_v3`, `screw_stand_far_end_v3` |
| `Plate22_exit_housing_v3.3mf` | `exit_bearing_housing_v3` | nothing |
| `Plate26_exit_hub_and_rail_caps.3mf` | `rear_inner_race_retainer_v4` (= `exit_rear_retainer_v4`) | `exit_carrier_v3`, `rail_cap_minus_x_v3`, `rail_cap_plus_x_v3` |
| `Plate32_print_tonight_PETG.3mf` | `screw_end_tower_v3`, `gear_tie`, `screen_mount_left`, `screen_mount_right` | `drum_gear_27T_clamp`, `screw_gear_15T_clamp`, `screw_stand_far_end_v4` |
| `Plate44_V0_left_holder_PETG.3mf` | `L1b_left_holder` (= `left_screw_end_holder_L1b`), `L3b_drill_template` (= `tools/tool_drill_template_L3b`) | nothing |
| `Plate10_optional_battery_pads_TPU.3mf` (optional) | all 3 pads, in TPU 95A, or cut them from EVA foam; the `battery_hold-down_pad` object is both hold-down pads | nothing |

`Plate29_gear_tie.3mf` and `Plate31_screen_mounts.3mf` hold the same gear tie and screen mounts as Plate 32, with nothing else on them.

**From the STL files in [../printed-parts/](../printed-parts/)** (no plate here holds them):

- Chassis: `frame`, `side_left`, `side_right`, `top_tie`
- Drum: `drum_v4`, `rope_maze_plate`, `bearing_holder_left_v2`, `bearing_holder_right_v2`, the 4 `bearing_cheek_*_v2`, `cheek_nut_keeper` (print 2)
- Level-wind: `drum_gear_27T`, `screw_gear_15T`, `screw_thrust_ring`, `fixed_roller_bracket_v3`, `traveller_frame_v4`
- Exit swivel: `exit_carrier_v6`, `exit_clamp_bar_left_v6`, `exit_clamp_bar_right_v6`
- Electronics mounts: `odrive_bracket_v6`, `front_board_plate_v3`, `fan_duct_frame`
- Rack mount: `rack_mount_10lb_test`, `rack_mount_nut_bar_left`, `rack_mount_nut_bar_right`
- Tools: `tools/tool_magnet_centring_cap`

Their plates are left out (account data), or they never had one: the exit carrier v6 and its two clamp bars were printed straight from their files, and Plates 34 to 36 were single STL files with no plate file.

## Every plate here

"Final" means the plate holds the final version of a part; "superseded history" means every part on it was replaced by a later version. "Never printed" plates were set up but not printed.

| File | Parts on it (name in the file = release part) | Material | Printer, layers | Status |
|---|---|---|---|---|
| `Plate7_exit_swivel.3mf` | `exit_bearing_housing`, `exit_carrier`, `front_outer_race_retainer` (1.2 mm), `rear_inner_race_retainer`, `rail_cap_minus_x`, `rail_cap_plus_x` (the first exit swivel) | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | superseded history |
| `Plate10_optional_battery_pads_TPU.3mf` | `battery_separator_pad`, `battery_hold-down_pad` (2 pads in one object) = `battery_hold_down_pad`, `battery_front_pad` | TPU 95A, or EVA foam instead (not stored) | P2S 0.4 mm; plain | final: all 3 pads (optional) |
| `Plate11_cover_left_v2.3mf` | `cover_left_v2` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | final: `cover_left_v2` |
| `Plate12_cover_right_v2.3mf` | `cover_right_v2` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | final: `cover_right_v2` |
| `Plate13_traveller_frame_v2.3mf` | `traveller_frame_v2` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | superseded history |
| `Plate14_gears_v2.3mf` | `drum_gear_81T_v2`, `screw_gear_45T_v2` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | superseded history |
| `Plate16_wago_bracket_v2.3mf` | `power_junction_bracket_v2` = `wago_bracket_v2` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | final: `wago_bracket_v2` |
| `Plate17_drum_v3_rope_holes.3mf` | `drum_v3` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | superseded history |
| `Plate19_rack_mount_and_no_sliding_nuts.3mf` | `QR_service_lid_v2`, `QR_finger_bar_v2` (the spring-latch rack mount, later replaced by the 10 lb test mount), `fixed_roller_bracket_v2`, `ODrive_bracket_v2`, `screw_end_tower_v2`, `screw_stand_far_end_v2` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | superseded history |
| `Plate20_exit_swivel_v2.3mf` | `exit_bearing_housing_v2`, `exit_carrier_v2`, `rail_cap_minus_x_v2`, `rail_cap_plus_x_v2` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | superseded history |
| `Plate21_weak_parts_v3.3mf` | `front_outer_race_retainer_v3` = `exit_front_retainer_v3`, `rear_IO_panel_v3` = `rear_io_panel_v3`, `ODrive_bracket_v3`, `rear_inner_race_retainer_v3`, `screw_stand_far_end_v3` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | partly final: `exit_front_retainer_v3`, `rear_io_panel_v3` |
| `Plate22_exit_housing_v3.3mf` | `exit_bearing_housing_v3` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | final: `exit_bearing_housing_v3` |
| `Plate24_catch_up_B.3mf` | `cover_left_v2`, `front_outer_race_retainer_v3` = `exit_front_retainer_v3`, `QR_service_lid_v2`, `QR_finger_bar_v2`, `screw_gear_45T_v2` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | partly final: `cover_left_v2`, `exit_front_retainer_v3` |
| `Plate25_catch_up_C.3mf` | `exit_bearing_housing_v3`, `fixed_roller_bracket_v2` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | partly final: `exit_bearing_housing_v3` |
| `Plate26_exit_hub_and_rail_caps.3mf` | `rear_inner_race_retainer_v4` = `exit_rear_retainer_v4`, `exit_carrier_v3`, `rail_cap_minus_x_v3`, `rail_cap_plus_x_v3` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | partly final: `exit_rear_retainer_v4` |
| `Plate27_big_teeth_gears_and_screw_holders.3mf` | `screw_end_tower_v3`, `drum_gear_27T` and `screw_gear_15T` (big teeth, before the nut pockets), `screw_stand_far_end_v4` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | partly final: `screw_end_tower_v3` |
| `Plate28_clamp_gears.3mf` | `drum_gear_27T_clamp`, `screw_gear_15T_clamp` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | superseded history |
| `Plate29_gear_tie.3mf` | `gear_tie` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | final: `gear_tie` |
| `Plate30_print_now_PETG.3mf` | `screw_end_tower_v3`, `gear_tie`, `drum_gear_27T_clamp`, `screw_gear_15T_clamp`, `screw_stand_far_end_v4` | PETG (stored) | P2S 0.4 mm; project, 0.20 mm, supports on | partly final: `screw_end_tower_v3`, `gear_tie` |
| `Plate31_screen_mounts.3mf` | `screen_mount_left`, `screen_mount_right` | PETG (not stored) | P2S 0.4 mm; plain, 0.20 mm | final: both screen mounts |
| `Plate32_print_tonight_PETG.3mf` | `screw_end_tower_v3`, `gear_tie`, `screen_mount_left`, `screen_mount_right`, `drum_gear_27T_clamp`, `screw_gear_15T_clamp`, `screw_stand_far_end_v4` | PETG (stored) | P2S 0.4 mm; project, 0.20 mm, supports on | partly final: `screw_end_tower_v3`, `gear_tie`, both screen mounts |
| `Plate41_side_right_v2_PETG.3mf` | `side_right_v2` (the pack strap 7 mm higher) | PETG (stored) | P2S 0.4 mm; project, 0.20 mm, supports on | superseded history, never printed: V0 kept `side_right` |
| `Plate42_V0_rope_guides_and_left_end_PETG.3mf` | `G1_fixed_pair_guide`, `G2a_traveller_guide_bottom`, `G2b_traveller_guide_top`, `L1_left_screw_end_holder`, `L2_tie_cap`, `L3_drill_template`, `L4_tie_nominal_gauge_27mm` | PETG (stored) | P2S 0.4 mm; project, 0.20 mm (the 3 guides 0.12 mm), supports off | superseded history, never printed: replaced by Plates 43 and 44 |
| `Plate43b_V0_square_frame_traveller_tie_PETG.3mf` | `square_frame_b`, `traveller_frame_b`, `left_tie_b` | PETG (stored) | P2S 0.4 mm; project, 0.20 mm (`square_frame_b` 0.12 mm), supports on the 2 frames | superseded history, never printed: its traveller touched the rope |
| `Plate43c_V0_square_frame_traveller_PETG.3mf` | `square_frame_b`, `traveller_frame_c` | PETG (stored) | P2S 0.4 mm; project, 0.20 mm (`square_frame_b` 0.12 mm), supports on both | superseded history, never printed: a fallback that was not needed |
| `Plate44_V0_left_holder_PETG.3mf` | `L1b_left_holder` = `left_screw_end_holder_L1b`, `L3b_drill_template` = `tools/tool_drill_template_L3b` | PETG (stored) | P2S 0.4 mm; project, 0.20 mm, supports off | final: both parts |
| `Plate44b_V0_left_holder_v2_PETG.3mf` | `L1b_v2_left_holder` (the left holder with the flat drawn in) | PETG (stored) | P2S 0.4 mm; project, 0.20 mm, supports off | superseded history, never printed: the printed L1b was filed by hand instead |

The final versions above were checked against the STL files in [../printed-parts/](../printed-parts/) by shape (volume, surface area and principal moments of inertia, all within 0.05 %). Superseded versions are listed in [../VERIFY_REPORT.md](../VERIFY_REPORT.md).

## About these files

- They are the maker's own plate files from the V0 build, unchanged. Each copy's SHA-256 checksum equals the original's.
- Open them in Bambu Studio. A plain plate opens with Bambu Studio's own settings for your printer; other slicers may import the geometry only.
- Every part was a fit test. Nothing is load-tested; every rating is a design estimate.
- V0 is a stopped prototype and is not recommended to build. See [../README.md](../README.md) and [../KNOWN_ISSUES.md](../KNOWN_ISSUES.md).

## Left out

Left out: holds account data. These files can't be edited (they are the maker's own projects), so they are not shipped. The final parts they held are in [../printed-parts/](../printed-parts/) as STL and STEP.

| Plate | Held (final versions in bold) |
|---|---|
| Plate 1 (frame, drum, cartridges) | **frame**; first drum and bearing holders |
| Plate 2 (side left) | **side_left** |
| Plate 3 (side right) | **side_right** |
| Plate 4 (cover left) | first left cover |
| Plate 5 (cover right) | first right cover |
| Plate 6 (drum gears and level-wind) | **top_tie**; first gears, rope clamp, roller bracket, tower, far-end stand, traveller |
| Plate 8 (rack mount and latch) | the spring-latch rack mount and the Ø12.4 drum |
| Plate 9 (electronics mounts and bearing cheeks) | **fan_duct_frame**; first exit swivel, board plate, standoffs, cheeks, ODrive bracket, screen frame, I/O panel, WAGO bracket |
| Plate 15 (fixed parts) | traveller v2, board plate v2, latch slider and trigger link v2 |
| Plate 18 (next print) | **drum_v4, rope_maze_plate, both bearing holders v2, the 4 bearing cheeks v2, 2 cheek nut keepers, wago_bracket_v2, magnet centring cap**; drum gear 81T v3, traveller v3 |
| Plate 23 (catch-up A) | **cover_right_v2, rear_io_panel_v3**; ODrive bracket v3, exit carrier v2, tower v2, rear retainer v3, far-end stand v3, rail caps v2 |
| Plate 33 (captive nut gears) | **drum_gear_27T, screw_gear_15T, screw_thrust_ring** |
| Plates 37, 38, 39 (board plate v3 with the ODrive bracket v5, and with each cover v2) | **front_board_plate_v3, cover_right_v2, cover_left_v2**; ODrive bracket v5 |
| Plate 40 (ODrive bracket v6) | **odrive_bracket_v6** |
| Plate 43 (square frame, traveller, tie) | **fixed_roller_bracket_v3, traveller_frame_v4**; the left tie |
| Nov 24 rack mount | **rack_mount_10lb_test, rack_mount_nut_bar_left, rack_mount_nut_bar_right** |

## Licence

Hardware design files: CERN-OHL-S-2.0 (see [../LICENSES.md](../LICENSES.md))
