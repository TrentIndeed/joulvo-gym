# Joulvo Gym V0: the 3D-printed prototype

> ## Not recommended to build
>
> V0 is a stopped prototype. **Nothing here is load-tested; every rating is a design estimate.** Every printed part was a fit
> test, printed to check that the parts go together, not to carry a workout. Its wiring is hard to assemble and runs close to
> moving parts, and its last test set ended with the motor's pull dropping to zero mid-rep. These files are published as a record
> of what was built and what went wrong. **V1 is the design going forward.**

## What V0 is

V0 is the first physical build of Joulvo Gym, an open-source smart gym in development: a motorised cable trainer that hangs on a
rack upright, with the resistance made by a direct-drive motor turning a rope drum. V0 was printed on a desktop printer (Bambu
Lab P2S; the first plates in PLA, later ones in PETG) from the October 2026 design, then fixed part by part through 44 print
plates as problems turned up during the build.

- Motor: APS 8072S outrunner (50 Kv), driving the drum through a clamp coupling, with an ODrive Pro controller.
- Drum: a printed drum on a 12 mm shaft, the rope's end held in a maze on its flange. A printed level-wind (two printed gears, a
  Tr8 lead screw, a traveller on an MGN15 rail) lays the rope on the drum; a printed swivel exit leads it out.
- Power: two 5S LiPo packs in series (10S, 42 V full) through a JBD BMS, a 40 A main fuse, and an XT60 charge port.
- Controls: a Raspberry Pi 4 with a 4 in touch screen, talking over USB to a controller board (a Teensy 4.0, later an ESP32-S3),
  which talks to the ODrive over CAN.

## Status

- **Stopped on November 27, 2026.** It reached 10 lb sets on the bench. It was stopped because its wiring was too hard to get
  right: the boards are mounted on the enclosure and the wires are not separated from the moving parts. The last set ended in a
  fault that cut the pull to zero mid-rep. See [KNOWN_ISSUES.md](KNOWN_ISSUES.md).
- Never load-tested. The bench tests ran at 10 lb and less, with the rope pulled by hand.
- **V1 is the design going forward.** These files are not V1, and nothing here should be read as V1's design.

## What's in this folder

| Path | What |
|---|---|
| [BUILD.md](BUILD.md) | The build, step by step, in the order it was built |
| [WIRING.md](WIRING.md) | The wiring as built: the power path, the BMS, the 5 V supply, CAN and USB, every wire's gauge and length |
| [build-along/](build-along/) | The two build-alongs to download: [electronics](build-along/V0_build_along_electronics.zip) and [breadboard](build-along/V0_build_along_breadboard.zip), voiced step-by-step pages that open offline from `index.html` |
| [assembly/](assembly/) | [`V0_full_assembly.step`](assembly/V0_full_assembly.step): every printed part in place, the main bought parts as plain labelled stand-ins (cylinders for the round ones, boxes for the rest) ([picture](assembly/V0_full_assembly.png)); `V0_assembly_with_placeholders.glb` has the same parts, with plain boxes for the bought ones; [the public Onshape document](https://cad.onshape.com/documents/5fc0a6c68ebba410275914a4/w/45bd1a47cc913affe6380898/e/d7b9dd8ff2ab1543b532f56c) ([how it was set up](assembly/ONSHAPE.md)) |
| [printed-parts/](printed-parts/) | The final as-built version of every printed part: one STL (as printed) and one STEP each, with a table of versions, print settings and hand fixes in its README. `tools/` holds a drill template and a magnet centring cap. [dxf/](printed-parts/dxf/) holds a 2D section of each part (outline and holes) |
| [print-plates/](print-plates/) | The maker's 45 print-plate files (3MF); the plates holding the final parts are listed first |
| [made-parts/](made-parts/) | The few cutting and drilling jobs (no machined parts) |
| [firmware/](firmware/) | The bench firmware V0 ran on an ESP32-S3 (standing in for the Teensy 4.0), capped at 20 lb, with the image V0 ran ready to flash in `prebuilt/` |
| [pi-app/](pi-app/) | The Raspberry Pi app as it ran on V0: the server that talks to the ESP32-S3 over USB, and the touch-screen kiosk |
| [BOM.md](BOM.md), [bom.csv](bom.csv) | The bought parts, with makers, part numbers and product links |
| [VENDOR_CAD.md](VENDOR_CAD.md) | Where each maker publishes its own CAD (none is included here) |
| [KNOWN_ISSUES.md](KNOWN_ISSUES.md) | Why V0 stopped, and every problem found |
| [docs/fig/](docs/fig/) | The drawings used in BUILD.md |
| [VERIFY_REPORT.md](VERIFY_REPORT.md), [manifest.json](manifest.json) | The checks run on this folder before release, and every file's size and checksum |
| [LICENSES.md](LICENSES.md), [LICENSES/](LICENSES/) | Which licence covers what, and the licence texts |

## Build V0 the way it was built

Not recommended: V1 is the version to wait for. The same order as the repository's front page.

1. Read the warnings: the note at the top of this page, [KNOWN_ISSUES.md](KNOWN_ISSUES.md) (why V0 stopped) and the
   repository's `SAFETY.md`.
2. Watch the videos: the launch video, https://youtu.be/UKiEwrVqwjg; the V0 video, https://youtu.be/jxUh8IuGAKQ.
3. Look at the 3D model: [assembly/V0_full_assembly.step](assembly/V0_full_assembly.step), or [the Onshape document](https://cad.onshape.com/documents/5fc0a6c68ebba410275914a4/w/45bd1a47cc913affe6380898/e/d7b9dd8ff2ab1543b532f56c).
4. Buy the parts: [BOM.md](BOM.md).
5. Print the final parts: the [print plates](print-plates/) that hold them, or the [STL files](printed-parts/) with the settings
   in their README.
6. Make the drilled and cut parts: [made-parts/](made-parts/).
7. The breadboard build-along first: [build-along/V0_build_along_breadboard.zip](build-along/V0_build_along_breadboard.zip).
8. Then the electronics build-along: [build-along/V0_build_along_electronics.zip](build-along/V0_build_along_electronics.zip).
9. Assemble the unit: [BUILD.md](BUILD.md), sections 1 to 17.
10. Wire it: [WIRING.md](WIRING.md) and [BUILD.md](BUILD.md) sections 18 to 22.
11. Flash the firmware and install the app: [firmware/](firmware/README.md), then [pi-app/](pi-app/README.md).
12. First start: [BUILD.md](BUILD.md) sections 23 and 24 and the [firmware README](firmware/README.md). There is no full
    commissioning procedure, nothing on raising the limits past the bench caps, and no hardware stop switch.
13. Read what went wrong: [KNOWN_ISSUES.md](KNOWN_ISSUES.md). V1 is the one to wait for.

## Not in this release

- **No maker's CAD.** The motor, controller, boards, screen, bearings, hubs and other bought parts are listed in the BOM; their
  CAD comes from their makers ([VENDOR_CAD.md](VENDOR_CAD.md)). In the full assembly they are plain stand-ins (cylinders and boxes).
- **No commissioning.** The firmware and the app are the bench versions V0 ran, capped at 20 lb; neither is commissioned for
  general use.

## Licences

Hardware (the parts, the plates, the DXF sections, the assembly, the parts list): CERN-OHL-S-2.0. Documentation, figures and
the build-alongs: CC BY-SA 4.0. Firmware and the Pi app: GPL-3.0.
Details in [LICENSES.md](LICENSES.md). The Joulvo name and logo are not licensed.

## Safety, in short

The packs can deliver very high current and hold enough energy to start a fire. The fuse block's battery-end bolt is live
whenever a pack is plugged in. The motor can drive the drum hard enough to trap fingers, hair or clothing. A printed part, the
rope or the rack mount can let go under load. V0 has no hardware stop switch: its off is unplugging a pack lead with the rope
still. It is not recommended to build.
