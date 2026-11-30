# V0 printed parts: DXF sections

> **Not recommended to build.** Every part here was a fit test, printed to check that the parts go together. Nothing here is load-tested; every rating is a design estimate.

One DXF per printed part, plus a second one for 19 parts that are not flat plates: 63 files in all. Each is a true section of the part's STEP file in [`..`](..), drawn flat, in **millimetres**, at full size. Two layers: `OUTLINE` (the outer boundary of each piece of the section) and `HOLES` (every boundary inside one: holes, nut pockets, slots).

[`contact_sheet.png`](contact_sheet.png) shows them all, drawn from these files (each tile to its own scale).

## How each section was taken

1. **Main section, `<part>.dxf`.** The part's largest flat face sets the view: the section plane is parallel to that face. To find where to cut, rays were cast from the face straight into the part and the depth of material behind it measured (the median, weighted by area, so the edges of holes do not count extra). That depth is the "plate" in the table. The plane sits at half that depth, so it cuts the plate at mid-thickness and shows its outline and the holes through it. Holes that start from the other side and stop short of the middle do not show.
2. **Cross section, `<part>_cross_section.dxf`,** only for parts much deeper than their plate (deeper than 2.5 times the plate and by more than 6 mm: the drum, the holders, the covers, the brackets). Its plane is at right angles to the main one, through the middle of the part's bounding box, along whichever of the two directions cuts more material. For the drum that is the plane through its axis; for the round flat parts (gears, retainers, thrust ring) the main section is already the one across the axis.
3. **How it is drawn.** As seen from outside the main face. Where the plane stands upright, the drawing's up is the unit's up (z); where it lies flat, the drawing's x is the unit's x. The coordinates are the unit's own, moved onto the plane: x to the right, y to the back, z up, in mm (the same frame as the STEP files).

These are outlines for reference, for checking a print or a hole pattern, or for starting a drawing. Most parts are 3D prints with ribs, chamfers and pockets that a single section cannot show: the STEP file is the full part.

## The files

Size: width x height of the drawing. Plate: the depth of material behind the main face (the plane is at half of it).

| Part | Main section | Plane | Seen | Plate (mm) | Size (mm) | Holes | Cross section |
|---|---|---|---|---:|---|---:|---|
| `frame` | [`frame.dxf`](frame.dxf) | z = -3.17 | from below (-z) | 6.35 | 251.0 x 123.35 | 27 | [`frame_cross_section.dxf`](frame_cross_section.dxf): y = -75.33, 251.0 x 86.85 |
| `side_left` | [`side_left.dxf`](side_left.dxf) | z = -3.17 | from below (-z) | 6.35 | 171.6 x 159.13 | 4 | [`side_left_cross_section.dxf`](side_left_cross_section.dxf): x = -24.30, 118.2 x 100.4 |
| `side_right` | [`side_right.dxf`](side_right.dxf) | z = -3.17 | from below (-z) | 6.35 | 119.35 x 169.5 | 5 | [`side_right_cross_section.dxf`](side_right_cross_section.dxf): x = 221.75, 36.75 x 99.8 |
| `top_tie` | [`top_tie.dxf`](top_tie.dxf) | z = 74.50 | from below (-z) | 10.0 | 38.0 x 103.0 | 0 |  |
| `cover_left_v2` | [`cover_left_v2.dxf`](cover_left_v2.dxf) | z = 95.00 | from above (+z) | 3.0 | 201.7 x 111.95 | 0 | [`cover_left_v2_cross_section.dxf`](cover_left_v2_cross_section.dxf): y = -78.14, 202.1 x 96.5 |
| `cover_right_v2` | [`cover_right_v2.dxf`](cover_right_v2.dxf) | z = 95.00 | from below (-z) | 3.0 | 207.6 x 161.45 | 4 | [`cover_right_v2_cross_section.dxf`](cover_right_v2_cross_section.dxf): y = -52.25, 208.0 x 96.5 |
| `rear_io_panel_v3` | [`rear_io_panel_v3.dxf`](rear_io_panel_v3.dxf) | y = 31.00 | from the back (+y) | 3.0 | 24.1 x 49.6 | 1 |  |
| `screen_mount_left` | [`screen_mount_left.dxf`](screen_mount_left.dxf) | y = -121.85 | from the back (+y) | 2.98 | 14.48 x 60.7 | 2 | [`screen_mount_left_cross_section.dxf`](screen_mount_left_cross_section.dxf): x = -30.26, 2.98 x 60.7 |
| `screen_mount_right` | [`screen_mount_right.dxf`](screen_mount_right.dxf) | y = -121.85 | from the back (+y) | 2.98 | 27.4 x 60.7 | 2 | [`screen_mount_right_cross_section.dxf`](screen_mount_right_cross_section.dxf): z = 39.85, 38.0 x 13.59 |
| `drum_v4` | [`drum_v4.dxf`](drum_v4.dxf) | x = 171.87 | from the right (+x) | 6.35 | 53.0 x 53.0 | 1 | [`drum_v4_cross_section.dxf`](drum_v4_cross_section.dxf): z = 42.95, 112.7 x 54.0 |
| `rope_maze_plate` | [`rope_maze_plate.dxf`](rope_maze_plate.dxf) | x = 58.84 | from the right (+x) | 7.0 | 53.6 x 53.6 | 6 |  |
| `bearing_holder_left_v2` | [`bearing_holder_left_v2.dxf`](bearing_holder_left_v2.dxf) | x = 43.94 | from the right (+x) | 8.4 | 53.0 x 63.0 | 3 | [`bearing_holder_left_v2_cross_section.dxf`](bearing_holder_left_v2_cross_section.dxf): z = 31.50, 8.4 x 53.0 |
| `bearing_holder_right_v2` | [`bearing_holder_right_v2.dxf`](bearing_holder_right_v2.dxf) | x = 185.00 | from the left (-x) | 8.4 | 53.0 x 63.0 | 3 | [`bearing_holder_right_v2_cross_section.dxf`](bearing_holder_right_v2_cross_section.dxf): z = 31.50, 8.4 x 53.0 |
| `bearing_cheek_left_front_v2` | [`bearing_cheek_left_front_v2.dxf`](bearing_cheek_left_front_v2.dxf) | x = 38.74 | from the right (+x) | 2.0 | 53.0 x 42.0 | 3 |  |
| `bearing_cheek_left_rear_v2` | [`bearing_cheek_left_rear_v2.dxf`](bearing_cheek_left_rear_v2.dxf) | x = 49.14 | from the right (+x) | 2.0 | 53.0 x 42.0 | 3 |  |
| `bearing_cheek_right_front_v2` | [`bearing_cheek_right_front_v2.dxf`](bearing_cheek_right_front_v2.dxf) | x = 179.80 | from the left (-x) | 2.0 | 53.0 x 42.0 | 3 |  |
| `bearing_cheek_right_rear_v2` | [`bearing_cheek_right_rear_v2.dxf`](bearing_cheek_right_rear_v2.dxf) | x = 190.20 | from the left (-x) | 2.0 | 53.0 x 42.0 | 3 |  |
| `cheek_nut_keeper` | [`cheek_nut_keeper.dxf`](cheek_nut_keeper.dxf) | x = 51.62 | from the right (+x) | 2.95 | 53.0 x 41.0 | 3 |  |
| `drum_gear_27T` | [`drum_gear_27T.dxf`](drum_gear_27T.dxf) | x = 199.00 | from the right (+x) | 5.0 | 65.98 x 65.89 | 5 |  |
| `screw_gear_15T` | [`screw_gear_15T.dxf`](screw_gear_15T.dxf) | x = 198.00 | from the right (+x) | 7.0 | 41.35 x 41.24 | 5 |  |
| `screw_thrust_ring` | [`screw_thrust_ring.dxf`](screw_thrust_ring.dxf) | x = 214.00 | from the right (+x) | 5.0 | 14.6 x 14.6 | 1 |  |
| `gear_tie` | [`gear_tie.dxf`](gear_tie.dxf) | z = 64.50 | from above (+z) | 3.0 | 15.9 x 83.9 | 0 | [`gear_tie_cross_section.dxf`](gear_tie_cross_section.dxf): x = 185.95, 55.85 x 11.0 |
| `screw_end_tower_v3` | [`screw_end_tower_v3.dxf`](screw_end_tower_v3.dxf) | y = -129.68 | from the front (-y) | 6.35 | 39.0 x 65.0 | 0 | [`screw_end_tower_v3_cross_section.dxf`](screw_end_tower_v3_cross_section.dxf): x = 205.50, 33.85 x 65.0 |
| `left_screw_end_holder_L1b` | [`left_screw_end_holder_L1b.dxf`](left_screw_end_holder_L1b.dxf) | x = 31.02 | from the left (-x) | 13.05 | 33.0 x 69.0 | 1 |  |
| `fixed_roller_bracket_v3` | [`fixed_roller_bracket_v3.dxf`](fixed_roller_bracket_v3.dxf) | y = -128.50 | from the back (+y) | 11.0 | 80.0 x 79.5 | 2 |  |
| `traveller_frame_v4` | [`traveller_frame_v4.dxf`](traveller_frame_v4.dxf) | z = 20.77 | from below (-z) | 9.55 | 51.78 x 32.4 | 6 | [`traveller_frame_v4_cross_section.dxf`](traveller_frame_v4_cross_section.dxf): y = -105.80, 51.78 x 48.6 |
| `exit_bearing_housing_v3` | [`exit_bearing_housing_v3.dxf`](exit_bearing_housing_v3.dxf) | y = -141.35 | from the back (+y) | 8.7 | 80.0 x 80.0 | 5 | [`exit_bearing_housing_v3_cross_section.dxf`](exit_bearing_housing_v3_cross_section.dxf): x = 128.62, 26.7 x 80.0 |
| `exit_front_retainer_v3` | [`exit_front_retainer_v3.dxf`](exit_front_retainer_v3.dxf) | y = -165.70 | from the back (+y) | 4.0 | 80.0 x 80.0 | 5 |  |
| `exit_rear_retainer_v4` | [`exit_rear_retainer_v4.dxf`](exit_rear_retainer_v4.dxf) | y = -143.20 | from the front (-y) | 5.0 | 45.0 x 45.0 | 4 |  |
| `exit_carrier_v6` | [`exit_carrier_v6.dxf`](exit_carrier_v6.dxf) | x = 136.70 | from the right (+x) | 4.15 | 48.47 x 71.0 | 2 | [`exit_carrier_v6_cross_section.dxf`](exit_carrier_v6_cross_section.dxf): z = 45.00, 51.44 x 50.2 |
| `exit_clamp_bar_left_v6` | [`exit_clamp_bar_left_v6.dxf`](exit_clamp_bar_left_v6.dxf) | y = -197.90 | from the front (-y) | 3.6 | 14.51 x 66.6 | 2 |  |
| `exit_clamp_bar_right_v6` | [`exit_clamp_bar_right_v6.dxf`](exit_clamp_bar_right_v6.dxf) | y = -197.90 | from the front (-y) | 3.6 | 14.51 x 66.6 | 2 |  |
| `odrive_bracket_v6` | [`odrive_bracket_v6.dxf`](odrive_bracket_v6.dxf) | x = 212.80 | from the left (-x) | 8.0 | 71.5 x 77.7 | 4 | [`odrive_bracket_v6_cross_section.dxf`](odrive_bracket_v6_cross_section.dxf): z = 37.35, 8.0 x 70.0 |
| `front_board_plate_v3` | [`front_board_plate_v3.dxf`](front_board_plate_v3.dxf) | y = -130.50 | from the front (-y) | 6.0 | 43.3 x 77.5 | 10 | [`front_board_plate_v3_cross_section.dxf`](front_board_plate_v3_cross_section.dxf): x = -59.85, 16.5 x 77.5 |
| `wago_bracket_v2` | [`wago_bracket_v2.dxf`](wago_bracket_v2.dxf) | y = 0.42 | from the back (+y) | 4.05 | 17.2 x 39.1 | 2 | [`wago_bracket_v2_cross_section.dxf`](wago_bracket_v2_cross_section.dxf): x = 191.80, 27.95 x 42.9 |
| `fan_duct_frame` | [`fan_duct_frame.dxf`](fan_duct_frame.dxf) | y = -4.15 | from the front (-y) | 11.3 | 40.0 x 40.0 | 5 |  |
| `rack_mount_10lb_test` | [`rack_mount_10lb_test.dxf`](rack_mount_10lb_test.dxf) | y = -8.65 | from the front (-y) | 10.0 | 106.4 x 72.0 | 4 | [`rack_mount_10lb_test_cross_section.dxf`](rack_mount_10lb_test_cross_section.dxf): z = 39.00, 110.0 x 82.3 |
| `rack_mount_nut_bar_left` | [`rack_mount_nut_bar_left.dxf`](rack_mount_nut_bar_left.dxf) | y = -25.80 | from the back (+y) | 5.2 | 20.6 x 66.8 | 2 |  |
| `rack_mount_nut_bar_right` | [`rack_mount_nut_bar_right.dxf`](rack_mount_nut_bar_right.dxf) | y = -25.80 | from the back (+y) | 5.2 | 19.8 x 66.6 | 2 |  |
| `battery_hold_down_pad` | [`battery_hold_down_pad.dxf`](battery_hold_down_pad.dxf) | z = 69.00 | from below (-z) | 1.0 | 39.0 x 10.0 | 0 |  |
| `battery_separator_pad` | [`battery_separator_pad.dxf`](battery_separator_pad.dxf) | z = 34.50 | from below (-z) | 2.0 | 43.0 x 141.0 | 0 |  |
| `battery_front_pad` | [`battery_front_pad.dxf`](battery_front_pad.dxf) | y = -133.25 | from the front (-y) | 1.5 | 37.01 x 62.01 | 0 |  |
| `tool_drill_template_L3b` | [`tool_drill_template_L3b.dxf`](tool_drill_template_L3b.dxf) | z = 4.50 | from below (-z) | 9.0 | 24.0 x 31.0 | 2 |  |
| `tool_magnet_centring_cap` | [`tool_magnet_centring_cap.dxf`](tool_magnet_centring_cap.dxf) | z = 5.00 | from above (+z) | 5.0 | 18.0 x 18.0 | 1 |  |

The two `tool_*` files are the printed tools in [`../tools/`](../tools/). Parts printed twice (the cheek nut keeper, the battery hold-down pad) have one file each.

Licence: hardware design files, CERN-OHL-S-2.0 (see [`../../LICENSES.md`](../../LICENSES.md)).
