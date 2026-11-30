# V0 print plates

> **Not recommended to build.** Every printed part of V0 was a fit test, printed to check that the parts go together. Nothing here is load-tested; every rating is a design estimate.

These are the maker's own print-plate files from the V0 build, as they were set up for printing V0 on a Bambu Lab P2S (0.4 mm nozzle): all 44 plate files and the plate file of the November 24 rack mount, 45 files in all (35.8 MB).

- 27 files are copied unchanged, byte for byte.
- 18 files (Plates 1 to 6, 8, 9, 15, 18, 23, 33, 37 to 40, 43 and the November 24 rack mount) are copies of the maker's files with only an account ID line removed from their model file; nothing else changed.

Two kinds of file:

- **Project** (26 files): a Bambu Studio project with the printer, filament and print settings saved in it. Most use 0.20 mm Standard, 15 % infill and 2 walls, with tree supports on or off as saved; the table gives the exceptions. Plates 1 to 6 are PLA, the later plates PETG.
- **Plain** (19 files): a plain 3MF plate, the parts laid flat on their print faces and arranged, with no slicer settings. V0 printed these on the same printer in PETG with 0.20 mm layers and 15 % infill, supports where [../printed-parts/README.md](../printed-parts/README.md) says.

Open them in Bambu Studio. Other slicers may import the geometry only. Object names inside the files are the names used while V0 was built; the tables give the release's part name where it differs.

## Print V0 as it ended

A builder printing V0 as it ended needs only the final version of each part. Many plates also hold older versions: delete those objects in the slicer before slicing. The plates below give each final part once.

| Plate file | Print | Delete before slicing |
|---|---|---|
| `Plate1_frame_drum_cartridges.3mf` | `frame` | `drum`, `cartridge_left`, `cartridge_right` |
| `Plate2_side_left.3mf` | `side_left` | nothing |
| `Plate3_side_right.3mf` | `side_right` | nothing |
| `Plate6_drum_gears_and_level-wind.3mf` | `top_tie` | `rope_clamp`, `fixed_roller_bracket`, `drum_gear_81T`, `screw_gear_45T`, `screw_end_tower`, `screw_stand_far_end`, `traveller_frame` |
| `Plate9_electronics_mounts_and_bearing_cheeks.3mf` | `fan_duct_frame` | everything else (25 objects): the 10 `standoff_*`, the first exit swivel (`exit_bearing_housing`, `exit_carrier`, `front_outer_race_retainer`, `rear_inner_race_retainer`, `rail_cap_minus_x`, `rail_cap_plus_x`), the 4 first `bearing_cheek_*`, `front_board_plate`, `ODrive_bracket`, `power_junction_bracket`, `rear_IO_panel`, `screen_retaining_frame` |
| `Plate11_cover_left_v2.3mf` | `cover_left_v2` | nothing |
| `Plate12_cover_right_v2.3mf` | `cover_right_v2` | nothing |
| `Plate18_next_print.3mf` | `drum_v4`, `rope_maze_plate`, `cartridge_left_v2` (= `bearing_holder_left_v2`), `cartridge_right_v2` (= `bearing_holder_right_v2`), the 4 `bearing_cheek_*_v2`, `cheek_nut_keeper_1` and `_2` (= `cheek_nut_keeper`, 2 off), `power_junction_bracket_v2` (= `wago_bracket_v2`), `magnet_cap` (= `tools/tool_magnet_centring_cap`) | `drum_gear_81T_v3`, `traveller_frame_v3` |
| `Plate21_weak_parts_v3.3mf` | `front_outer_race_retainer_v3` (= `exit_front_retainer_v3`), `rear_IO_panel_v3` (= `rear_io_panel_v3`, supports under its tabs and port frame) | `ODrive_bracket_v3`, `rear_inner_race_retainer_v3`, `screw_stand_far_end_v3` |
| `Plate22_exit_housing_v3.3mf` | `exit_bearing_housing_v3` | nothing |
| `Plate26_exit_hub_and_rail_caps.3mf` | `rear_inner_race_retainer_v4` (= `exit_rear_retainer_v4`) | `exit_carrier_v3`, `rail_cap_minus_x_v3`, `rail_cap_plus_x_v3` |
| `Plate32_print_tonight_PETG.3mf` | `screw_end_tower_v3`, `gear_tie`, `screen_mount_left`, `screen_mount_right` | `drum_gear_27T_clamp`, `screw_gear_15T_clamp`, `screw_stand_far_end_v4` |
| `Plate33_captive_nut_gears_PETG.3mf` | `drum_gear_27T_captive_nuts` (= `drum_gear_27T`), `screw_gear_15T_captive_nuts` (= `screw_gear_15T`), `screw_thrust_ring` (50 % infill, as saved) | nothing |
| `Plate37_board_plate_v3_and_ODrive_bracket_v5.3mf` | `front_board_plate_v3` | `ODrive_bracket_v5` |
| `Plate40_ODrive_bracket_v6_PETG.3mf` | `ODrive_bracket_v6` (= `odrive_bracket_v6`) | nothing |
| `Plate43_V0_square_frame_traveller_tie_PETG.3mf` | `square_frame_v3_volcanoes` (= `fixed_roller_bracket_v3`, 0.12 mm layers), `traveller_frame_v4_volcanoes` (= `traveller_frame_v4`) | `left_tie` |
| `Plate44_V0_left_holder_PETG.3mf` | `L1b_left_holder` (= `left_screw_end_holder_L1b`), `L3b_drill_template` (= `tools/tool_drill_template_L3b`) | nothing |
| `Nov24_rack_mount_V0_mount_and_screen_side.3mf` | `V0_tonight_mount` (= `rack_mount_10lb_test`), `V0_tonight_bar_left` (= `rack_mount_nut_bar_left`), `V0_tonight_bar_right` (= `rack_mount_nut_bar_right`), on its plate 1; its plate 2 is empty | nothing |
| `Plate10_optional_battery_pads_TPU.3mf` (optional) | all 3 pads, in TPU 95A, or cut them from EVA foam; the `battery_hold-down_pad` object is both hold-down pads | nothing |

The same final versions are also on other plates, with other parts to delete: `cover_left_v2` on Plates 24 and 39, `cover_right_v2` on Plates 23 and 38, `front_board_plate_v3` on Plates 38 and 39, `rear_io_panel_v3` on Plate 23, `exit_front_retainer_v3` on Plate 24, `exit_bearing_housing_v3` on Plate 25, `wago_bracket_v2` alone on Plate 16, `screw_end_tower_v3` on Plates 27 and 30, `gear_tie` on Plate 30 and alone on Plate 29, the screen mounts alone on Plate 31.

**From the STL files in [../printed-parts/](../printed-parts/)** (no plate holds them): `exit_carrier_v6`, `exit_clamp_bar_left_v6` and `exit_clamp_bar_right_v6`. They were printed straight from their files. Plates 34 to 36 were single STL files with no plate file (`front_board_plate_v3` and two ODrive brackets that were later replaced).

## Every plate here

"Final" means the plate holds the final version of a part; "superseded history" means every part on it was replaced by a later version. "Never printed" plates were set up but not printed. Unless the table says otherwise, a project uses 0.20 mm Standard, 15 % infill, 2 walls and tree supports, and a plain plate stores no settings.

| File | Parts on it (name in the file = release part) | Material | Kind, settings | Status |
|---|---|---|---|---|
| `Plate1_frame_drum_cartridges.3mf` | `frame`, `drum` (Ø12.1 bore), `cartridge_left`, `cartridge_right` | PLA (Bambu PLA Basic) | project | partly final: `frame` |
| `Plate2_side_left.3mf` | `side_left` | PLA (Bambu PLA Tough+) | project | final: `side_left` |
| `Plate3_side_right.3mf` | `side_right` | PLA (Bambu PLA Basic) | project | final: `side_right` |
| `Plate4_cover_left.3mf` | `cover_left` (first version) | PLA (Bambu PLA Basic) | project | superseded history |
| `Plate5_cover_right.3mf` | `cover_right` (first version) | PLA (Bambu PLA Basic) | project | superseded history |
| `Plate6_drum_gears_and_level-wind.3mf` | `top_tie`, `rope_clamp`, `fixed_roller_bracket`, `drum_gear_81T`, `screw_gear_45T`, `screw_end_tower`, `screw_stand_far_end`, `traveller_frame` | PLA (Bambu PLA Basic) | project, 3 walls | partly final: `top_tie` |
| `Plate7_exit_swivel.3mf` | `exit_bearing_housing`, `exit_carrier`, `front_outer_race_retainer` (1.2 mm), `rear_inner_race_retainer`, `rail_cap_minus_x`, `rail_cap_plus_x` (the first exit swivel) | PETG (not stored) | plain | superseded history |
| `Plate8_rack_mount_and_latch.3mf` | `QR_mating_plate`, `QR_rack_cheek_left`, `QR_rack_cheek_right`, `QR_latch_slider`, `QR_trigger_link`, `QR_finger_bar`, `QR_service_lid` (the spring-latch rack mount, later replaced by the 10 lb test mount), `drum_bore_12.4` | PETG (Generic PETG) | project | superseded history |
| `Plate9_electronics_mounts_and_bearing_cheeks.3mf` | `fan_duct_frame`; the first exit swivel (as on Plate 7), the 4 first `bearing_cheek_*`, `front_board_plate`, the 10 `standoff_*`, `ODrive_bracket`, `power_junction_bracket`, `rear_IO_panel`, `screen_retaining_frame` | PETG (Generic PETG) | project | partly final: `fan_duct_frame` |
| `Plate10_optional_battery_pads_TPU.3mf` | `battery_separator_pad`, `battery_hold-down_pad` (2 pads in one object) = `battery_hold_down_pad`, `battery_front_pad` | TPU 95A, or EVA foam instead (not stored) | plain | final: all 3 pads (optional) |
| `Plate11_cover_left_v2.3mf` | `cover_left_v2` | PETG (not stored) | plain | final: `cover_left_v2` |
| `Plate12_cover_right_v2.3mf` | `cover_right_v2` | PETG (not stored) | plain | final: `cover_right_v2` |
| `Plate13_traveller_frame_v2.3mf` | `traveller_frame_v2` | PETG (not stored) | plain | superseded history |
| `Plate14_gears_v2.3mf` | `drum_gear_81T_v2`, `screw_gear_45T_v2` | PETG (not stored) | plain | superseded history |
| `Plate15_fixed_parts.3mf` | `traveller_frame_v2`, `front_board_plate` (version 2), `QR_latch_slider_v2`, `QR_trigger_link_v2` | PETG (Generic PETG) | project | superseded history |
| `Plate16_wago_bracket_v2.3mf` | `power_junction_bracket_v2` = `wago_bracket_v2` | PETG (not stored) | plain | final: `wago_bracket_v2` |
| `Plate17_drum_v3_rope_holes.3mf` | `drum_v3` | PETG (not stored) | plain | superseded history |
| `Plate18_next_print.3mf` | `drum_v4`, `rope_maze_plate`, `cartridge_left_v2` = `bearing_holder_left_v2`, `cartridge_right_v2` = `bearing_holder_right_v2`, the 4 `bearing_cheek_*_v2`, `cheek_nut_keeper_1` and `_2` = `cheek_nut_keeper`, `power_junction_bracket_v2` = `wago_bracket_v2`, `magnet_cap` = `tools/tool_magnet_centring_cap`, `drum_gear_81T_v3`, `traveller_frame_v3` | PETG (Generic PETG) | project | partly final: every part but `drum_gear_81T_v3` and `traveller_frame_v3` |
| `Plate19_rack_mount_and_no_sliding_nuts.3mf` | `QR_service_lid_v2`, `QR_finger_bar_v2`, `fixed_roller_bracket_v2`, `ODrive_bracket_v2`, `screw_end_tower_v2`, `screw_stand_far_end_v2` | PETG (not stored) | plain | superseded history |
| `Plate20_exit_swivel_v2.3mf` | `exit_bearing_housing_v2`, `exit_carrier_v2`, `rail_cap_minus_x_v2`, `rail_cap_plus_x_v2` | PETG (not stored) | plain | superseded history |
| `Plate21_weak_parts_v3.3mf` | `front_outer_race_retainer_v3` = `exit_front_retainer_v3`, `rear_IO_panel_v3` = `rear_io_panel_v3`, `ODrive_bracket_v3`, `rear_inner_race_retainer_v3`, `screw_stand_far_end_v3` | PETG (not stored) | plain | partly final: `exit_front_retainer_v3`, `rear_io_panel_v3` |
| `Plate22_exit_housing_v3.3mf` | `exit_bearing_housing_v3` | PETG (not stored) | plain | final: `exit_bearing_housing_v3` |
| `Plate23_catch_up_A.3mf` | `cover_right_v2`, `rear_IO_panel_v3` = `rear_io_panel_v3`, `ODrive_bracket_v3`, `exit_carrier_v2`, `screw_end_tower_v2`, `rear_inner_race_retainer_v3`, `screw_stand_far_end_v3`, `rail_cap_minus_x_v2`, `rail_cap_plus_x_v2` | PETG (Generic PETG) | project | partly final: `cover_right_v2`, `rear_io_panel_v3` |
| `Plate24_catch_up_B.3mf` | `cover_left_v2`, `front_outer_race_retainer_v3` = `exit_front_retainer_v3`, `QR_service_lid_v2`, `QR_finger_bar_v2`, `screw_gear_45T_v2` | PETG (not stored) | plain | partly final: `cover_left_v2`, `exit_front_retainer_v3` |
| `Plate25_catch_up_C.3mf` | `exit_bearing_housing_v3`, `fixed_roller_bracket_v2` | PETG (not stored) | plain | partly final: `exit_bearing_housing_v3` |
| `Plate26_exit_hub_and_rail_caps.3mf` | `rear_inner_race_retainer_v4` = `exit_rear_retainer_v4`, `exit_carrier_v3`, `rail_cap_minus_x_v3`, `rail_cap_plus_x_v3` | PETG (not stored) | plain | partly final: `exit_rear_retainer_v4` |
| `Plate27_big_teeth_gears_and_screw_holders.3mf` | `screw_end_tower_v3`, `drum_gear_27T` and `screw_gear_15T` (big teeth, before the nut pockets), `screw_stand_far_end_v4` | PETG (not stored) | plain | partly final: `screw_end_tower_v3` |
| `Plate28_clamp_gears.3mf` | `drum_gear_27T_clamp`, `screw_gear_15T_clamp` | PETG (not stored) | plain | superseded history |
| `Plate29_gear_tie.3mf` | `gear_tie` | PETG (not stored) | plain | final: `gear_tie` |
| `Plate30_print_now_PETG.3mf` | `screw_end_tower_v3`, `gear_tie`, `drum_gear_27T_clamp`, `screw_gear_15T_clamp`, `screw_stand_far_end_v4` | PETG (Generic PETG) | project | partly final: `screw_end_tower_v3`, `gear_tie` |
| `Plate31_screen_mounts.3mf` | `screen_mount_left`, `screen_mount_right` | PETG (not stored) | plain | final: both screen mounts |
| `Plate32_print_tonight_PETG.3mf` | `screw_end_tower_v3`, `gear_tie`, `screen_mount_left`, `screen_mount_right`, `drum_gear_27T_clamp`, `screw_gear_15T_clamp`, `screw_stand_far_end_v4` | PETG (Generic PETG) | project | partly final: `screw_end_tower_v3`, `gear_tie`, both screen mounts |
| `Plate33_captive_nut_gears_PETG.3mf` | `drum_gear_27T_captive_nuts` = `drum_gear_27T`, `screw_gear_15T_captive_nuts` = `screw_gear_15T`, `screw_thrust_ring` | PETG (Generic PETG) | project, 50 % infill | final: both gears and the thrust ring |
| `Plate37_board_plate_v3_and_ODrive_bracket_v5.3mf` | `front_board_plate_v3`, `ODrive_bracket_v5` | PETG (Generic PETG) | project | partly final: `front_board_plate_v3` |
| `Plate38_cover_right_v2_board_plate_v3_ODrive_bracket_v5.3mf` | `cover_right_v2`, `front_board_plate_v3`, `ODrive_bracket_v5` | PETG (Generic PETG) | project | partly final: `cover_right_v2`, `front_board_plate_v3` |
| `Plate39_cover_left_v2_board_plate_v3_ODrive_bracket_v5.3mf` | `cover_left_v2`, `front_board_plate_v3`, `ODrive_bracket_v5` | PETG (Generic PETG) | project | partly final: `cover_left_v2`, `front_board_plate_v3` |
| `Plate40_ODrive_bracket_v6_PETG.3mf` | `ODrive_bracket_v6` = `odrive_bracket_v6` | PETG (Generic PETG) | project | final: `odrive_bracket_v6` |
| `Plate41_side_right_v2_PETG.3mf` | `side_right_v2` (the pack strap 7 mm higher) | PETG (Generic PETG) | project | superseded history, never printed: V0 kept `side_right` |
| `Plate42_V0_rope_guides_and_left_end_PETG.3mf` | `G1_fixed_pair_guide`, `G2a_traveller_guide_bottom`, `G2b_traveller_guide_top`, `L1_left_screw_end_holder`, `L2_tie_cap`, `L3_drill_template`, `L4_tie_nominal_gauge_27mm` | PETG (Generic PETG) | project, the 3 guides 0.12 mm, supports off | superseded history, never printed: replaced by Plates 43 and 44 |
| `Plate43_V0_square_frame_traveller_tie_PETG.3mf` | `square_frame_v3_volcanoes` = `fixed_roller_bracket_v3`, `traveller_frame_v4_volcanoes` = `traveller_frame_v4`, `left_tie` | PETG (Generic PETG) | project, the square frame 0.12 mm | partly final: `fixed_roller_bracket_v3`, `traveller_frame_v4` |
| `Plate43b_V0_square_frame_traveller_tie_PETG.3mf` | `square_frame_b`, `traveller_frame_b`, `left_tie_b` | PETG (Generic PETG) | project, `square_frame_b` 0.12 mm, supports on the 2 frames only | superseded history, never printed: its traveller touched the rope |
| `Plate43c_V0_square_frame_traveller_PETG.3mf` | `square_frame_b`, `traveller_frame_c` | PETG (Generic PETG) | project, `square_frame_b` 0.12 mm, supports on both | superseded history, never printed: a fallback that was not needed |
| `Plate44_V0_left_holder_PETG.3mf` | `L1b_left_holder` = `left_screw_end_holder_L1b`, `L3b_drill_template` = `tools/tool_drill_template_L3b` | PETG (Generic PETG) | project, supports off | final: both parts |
| `Plate44b_V0_left_holder_v2_PETG.3mf` | `L1b_v2_left_holder` (the left holder with the flat drawn in) | PETG (Generic PETG) | project, supports off | superseded history, never printed: the printed L1b was filed by hand instead |
| `Nov24_rack_mount_V0_mount_and_screen_side.3mf` | `V0_tonight_mount` = `rack_mount_10lb_test`, `V0_tonight_bar_left` = `rack_mount_nut_bar_left`, `V0_tonight_bar_right` = `rack_mount_nut_bar_right` (plate 1, "rack mount"); plate 2 ("screen side") is empty | PETG (Generic PETG) | project, 25 % infill, 4 walls on the mount, supports off | final: the mount and both nut bars |

The final versions above were checked against the STL files in [../printed-parts/](../printed-parts/) by shape (volume, surface area and principal moments of inertia, all within 0.05 %). Superseded versions are listed in [../VERIFY_REPORT.md](../VERIFY_REPORT.md).

## About these files

- They are the maker's own plate files from the V0 build. 27 are unchanged: each copy's SHA-256 checksum equals the original's. The other 18 are copies of the maker's files with only an account ID line removed from their model file; nothing else changed.
- Open them in Bambu Studio. A plain plate opens with Bambu Studio's own settings for your printer; other slicers may import the geometry only.
- Every part was a fit test. Nothing is load-tested; every rating is a design estimate.
- V0 is a stopped prototype and is not recommended to build. See [../README.md](../README.md) and [../KNOWN_ISSUES.md](../KNOWN_ISSUES.md).

## Licence

Hardware design files: CERN-OHL-S-2.0 (see [../LICENSES.md](../LICENSES.md))
