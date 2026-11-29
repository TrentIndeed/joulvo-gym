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
| [printed-parts/](printed-parts/) | The final as-built version of every printed part: one STL (as printed) and one STEP each, with a table of versions, print settings and hand fixes in its README. `tools/` holds a drill template and a magnet centring cap |
| [made-parts/](made-parts/) | The few cutting and drilling jobs (no machined parts) |
| [assembly/](assembly/) | `V0_assembly_with_placeholders.glb`: V0's printed parts in place, with the main bought parts as plain labelled boxes (not their CAD; positions from the CAD model, approximate) |
| [BOM.md](BOM.md), [bom.csv](bom.csv) | The bought parts, with makers, part numbers and product links |
| [VENDOR_CAD.md](VENDOR_CAD.md) | Where each maker publishes its own CAD (none is included here) |
| [BUILD.md](BUILD.md) | The build, step by step, in the order it was built |
| [WIRING.md](WIRING.md) | The wiring as built: the power path, the BMS, the 5 V supply, CAN and USB, every wire's gauge and length |
| [KNOWN_ISSUES.md](KNOWN_ISSUES.md) | Why V0 stopped, and every problem found |
| [docs/fig/](docs/fig/) | The drawings used in BUILD.md |
| [VERIFY_REPORT.md](VERIFY_REPORT.md), [manifest.json](manifest.json) | The checks run on this folder before release, and every file's size and checksum |
| [LICENSES.md](LICENSES.md), [LICENSES/](LICENSES/) | Which licence covers what, and the licence texts |

## Not in this release

- **The control software and firmware** (the Pi's app and the controller's program) are not part of this release.
- **No maker's CAD.** The motor, controller, boards, screen, bearings, hubs and other bought parts are listed in the BOM; their
  CAD comes from their makers ([VENDOR_CAD.md](VENDOR_CAD.md)).
- **No slicer projects.** The STL files are the parts as they were printed; set up your own slicer.

## Licences

Hardware (the parts, the parts list): CERN-OHL-S-2.0. Documentation and figures: CC BY-SA 4.0. Scripts (none yet): GPL-3.0.
Details in [LICENSES.md](LICENSES.md). The Joulvo name and logo are not licensed.

## Safety, in short

The packs can deliver very high current and hold enough energy to start a fire. The fuse block's battery-end bolt is live
whenever a pack is plugged in. The motor can drive the drum hard enough to trap fingers, hair or clothing. A printed part, the
rope or the rack mount can let go under load. V0 has no hardware stop switch: its off is unplugging a pack lead with the rope
still. It is not recommended to build.
