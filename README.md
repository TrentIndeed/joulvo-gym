<p align="center"><a href="https://joulvo.com"><img src="docs/img/v1-covers-on.webp" alt="V1, the current design: a CAD preview picture" width="100%"></a></p>

<h1 align="center">Joulvo Gym</h1>
<p align="center"><b>The open-source smart gym, in development.</b><br>
<sub>Formerly Kinetiq Gym. Same project, new name.</sub><br>
<a href="https://joulvo.com">joulvo.com</a> · <a href="https://joulvo.com/build">The build</a> · <a href="https://joulvo.com/build#parts">Parts &amp; cost</a> · <a href="https://joulvo.com/build#software">App</a> · <a href="https://joulvo.com/#support">Support</a> · <a href="docs/roadmap.md">Roadmap</a> · <a href="https://joulvo.com/#join">Follow the build &amp; kit waitlist</a></p>

A direct-drive motor turns a rope drum, a geared rope guide lays the rope, and the controller sets the resistance in software.
It mounts on a rack upright. The design is built to be trained with, built, modified and programmed.

> **Status: open hardware in development. CAD only: nothing is built in metal or load-tested yet.** The current design, V1,
> is drawn in CAD and still under review; a 3D-printed prototype of the earlier design (V0) was built and tested on the bench, and
> is now stopped. **V1's CAD, build files and software are released after a prototype has been built and load-tested**, so what
> you download is something that has actually worked. For now, this repository holds the documentation, the pictures and V0's
> files: its design, its firmware and its Pi app.
>
> V0 is the earlier design: a 3D-printed prototype, now stopped. Its files are in [v0/](v0/). They have not been load-tested.
> Building V0 is not recommended: V1 is the version to wait for.

## V0 files

V0 as it was built, stopped on November 27, 2026. Not load-tested, and not recommended to build.

| What | Where |
|---|---|
| Build instructions | [v0/BUILD.md](v0/BUILD.md): every step, in the order V0 was built |
| Wiring | [v0/WIRING.md](v0/WIRING.md): the power path, the BMS, the 5 V supply, CAN and USB, every wire's gauge and length |
| Build-alongs (download) | [electronics](v0/build-along/V0_build_along_electronics.zip) and [breadboard](v0/build-along/V0_build_along_breadboard.zip): voiced step-by-step pages; unzip and open `index.html`, no internet needed ([how](v0/build-along/README.md)) |
| Full 3D model | [v0/assembly/V0_full_assembly.step](v0/assembly/V0_full_assembly.step): every printed part in place, the bought parts as plain labelled stand-ins (cylinders for the round ones, boxes for the rest) ([picture](v0/assembly/V0_full_assembly.png)) |
| Onshape | [the full model in Onshape](https://cad.onshape.com/documents/5fc0a6c68ebba410275914a4/w/45bd1a47cc913affe6380898/e/d7b9dd8ff2ab1543b532f56c): opens in a browser with a free Onshape account ([how it was set up](v0/assembly/ONSHAPE.md)) |
| Printed parts | [STL and STEP](v0/printed-parts/) for every part, [DXF outlines](v0/printed-parts/dxf/), and the [print plates](v0/print-plates/) (Bambu Studio 3MF) |
| Firmware | [v0/firmware/](v0/firmware/): the bench firmware V0 ran on an ESP32-S3, capped at 20 lb |
| Pi app | [v0/pi-app/](v0/pi-app/): the touch-screen app and the server on the Raspberry Pi |
| Parts list | [v0/BOM.md](v0/BOM.md) ([CSV](v0/bom.csv)) |
| Known issues | [v0/KNOWN_ISSUES.md](v0/KNOWN_ISSUES.md): why V0 stopped and every problem found |

## Build V0 the way I did

Building V0 is not recommended: V1 is the version to wait for. If you build it anyway, this is the order V0 was built in.

1. **Read the warnings first.** [SAFETY.md](SAFETY.md), the note at the top of [v0/README.md](v0/README.md), and
   [v0/KNOWN_ISSUES.md](v0/KNOWN_ISSUES.md): why V0 stopped (the wiring, and a fault that dropped the pull to zero mid-rep).
2. **Watch the videos.** The launch video: https://youtu.be/UKiEwrVqwjg. The V0 video: https://youtu.be/jxUh8IuGAKQ.
3. **Look at the 3D model.** [V0_full_assembly.step](v0/assembly/V0_full_assembly.step) opens in most CAD programs; the [Onshape
   document](https://cad.onshape.com/documents/5fc0a6c68ebba410275914a4/w/45bd1a47cc913affe6380898/e/d7b9dd8ff2ab1543b532f56c) opens it in a browser.
4. **Buy the parts.** [v0/BOM.md](v0/BOM.md) lists every bought part with its maker, part number and a product link.
5. **Print the parts.** The final parts only: the [print plates](v0/print-plates/) that hold them (Bambu Studio 3MF, list at the
   top of that page), or the [STL files](v0/printed-parts/) with the settings in their README. Every printed part was a fit
   test.
6. **Make the drilled and cut parts.** [v0/made-parts/](v0/made-parts/): a few holes, a filed flat, parts cut to length. No
   machining.
7. **Breadboard build-along first.** [V0_build_along_breadboard.zip](v0/build-along/V0_build_along_breadboard.zip): the
   controller, the CAN board, the packs and the BMS wired on the bench, one cable per step, with meter checks.
8. **Then the electronics build-along.** [V0_build_along_electronics.zip](v0/build-along/V0_build_along_electronics.zip): the
   same wiring done in the unit, with the soldering.
9. **Assemble the unit.** [v0/BUILD.md](v0/BUILD.md), sections 1 to 17: inserts, the bench groups, the frame, the drum, the
   level-wind, the boards and the screen.
10. **Wire it.** [v0/WIRING.md](v0/WIRING.md) and [v0/BUILD.md](v0/BUILD.md) sections 18 to 22: the fuse block, the packs,
    the BMS, the controls, then power on, the BMS settings and charging.
11. **Flash the firmware and install the app.** [v0/firmware/](v0/firmware/README.md) on the ESP32-S3, then
    [v0/pi-app/](v0/pi-app/README.md) on the Raspberry Pi.
12. **First start.** [v0/BUILD.md](v0/BUILD.md) sections 23 and 24 and the [firmware README](v0/firmware/README.md): set up the
    ODrive once over CAN (its firmware version, CAN node and rate, watchdog, then motor and encoder calibration), find the zero
    by reeling the rope in, then a few pounds. What is not written: there is no full commissioning procedure, nothing on raising
    the limits past the bench caps, and V0 never had a hardware stop switch; its off is pulling a pack plug with the rope still.
13. **Read what went wrong.** [v0/KNOWN_ISSUES.md](v0/KNOWN_ISSUES.md) lists every problem found and what was done about it.
    The plan for V1 is an electronics bay with the cables kept apart from everything that moves, in a metal box rather than
    printed parts. That is why V1 is the one to wait for.

<p align="center"><img src="docs/img/inside.webp" alt="Render with the covers shown see-through: the motor, the cable drum, the lead screw and the electronics" width="100%"></p>

| | |
|---|---|
| ![The drum's gear driving the level-wind](docs/img/gears.webp) | ![The unit on the rack](docs/img/rack.webp) |
| ![The touchscreen](docs/img/screen.webp) | ![The planned metal kit](docs/img/kit.webp) |

<sub>The picture at the top is a quick CAD preview of V1. The renders below show the earlier design (Blender); the display
content is illustrative.</sub>

## What it does

- **Programmable resistance:** a motor and a cable drum stand in for the weight stack, so the load is set in software.
- **Adjustable position:** it hangs on a rack upright at the height you want, and the cable exit swivels to follow the pull.
- **Training modes in software:** eccentric, chain-style and band-style resistance are designed as modes, not attachments.
- **Customizable hardware:** one frame with a lineup of stock motors, battery or wall power, and documented interfaces for your own.
- **Local and hackable:** its own controller and a Raspberry Pi, with no account or cloud service in the loop.

## The builds

V1 is the current design: an off-the-shelf motor turns a 1 in drum directly, with no belt or gear between them, inside a box of
five 3/8 in aluminum plates. Nothing is welded or turned on a lathe. The other four builds are V1 with a few parts swapped.
Parts lists and prices so far are on the [build preview](https://joulvo.com/build#parts).

| Build | Status | Resistance (design target, not built or tested) | Motor and controller | Power | Mount |
|---|---|---|---|---|---|
| V1 | CAD, not built yet | 180 lb | APS 8072S (MP80100 planned), ODrive Pro | 10S battery (2 x 5S LiPo) | rack upright, quick release |
| V1 (220 battery) | CAD first look | 220 lb; not yet calculated | Hobbywing XRotor V11130, Flipsky 75200 | 10S battery | rack upright |
| V1 wall power (220) | CAD first look | 220 lb; not yet calculated | APS 8072S, ODrive Pro with a regen clamp | 48 V, 1,000 W wall supply | rack upright |
| V1 budget wall power | CAD first look | 180 lb; waits on a bench test of its controller | APS 8072S (MP80100 planned), ODESC V4.2 | 48 V, 600 W wall supply | rack upright |
| V1 wall mount (300) | CAD first look | 300 lb; not yet calculated | Hobbywing XRotor V11130, Flipsky 75200 | 48 V, 1,000 W wall supply | wall studs |

The V1 budget wall power build is built first, with the APS 8072S: 3D-printed first to check the fit and the wiring, then in
aluminum. Its files are released once it has been built and tested. The plan is to move V1 and the budget build to the MP80100
motor later.

Nothing is built in metal or load-tested, so there are no ratings here: every number is a design estimate. The motors' torque
against current and the controllers' currents are still to be bench-tested. The reference pages under `docs/` still describe
the earlier design (October 2026) and are marked so; they are rewritten for V1 as it is confirmed.

## In this repository

| Path | What |
|---|---|
| `v0/` | V0's files: the 3D-printed prototype, stopped, not load-tested, not recommended to build (the box above) |
| `docs/` | build order, wiring, printing, modifying, setup and roadmap (drafts until testing), and the pictures in `docs/img/` |
| `bom/BOM.md` | the bill of materials |
| `SAFETY.md` | read before building or powering anything |
| `LICENSE.md`, `LICENSES/` | the licences, and the reserved name and logo |
| `CONTRIBUTING.md` | contributions (closed until the verified release) |

The website, joulvo.com, is not kept in this repository.

**Not here yet:** V1's CAD (STEP, DXF, editable source), print files, and its Pi, controller and phone software. They are
released together after testing. V0's files are in [v0/](v0/), with a "not recommended to build" note on top. Supplier CAD is
never included.

## Kits

The Joulvo Gym Kit, a metal kit (the frame plates, the drum parts, the rope exit and the rack mount, ready to bolt together) is planned
once a prototype passes load testing. Nothing is for sale yet. [Join the kit waitlist](https://joulvo.com/#join).

## Support and contributions

The CNC machine is already in the workshop; support now goes to prototype iterations and build support
([support the project](https://joulvo.com/#support)). **Contributions are closed until the verified release**: see
[CONTRIBUTING.md](CONTRIBUTING.md).

## Licence

For the verified release: hardware under CERN-OHL-S-2.0, documentation under CC BY-SA 4.0, software under GPL-3.0. V0's design
files come under CERN-OHL-S-2.0 too, and its firmware and Pi app under GPL-3.0. The
**Joulvo** and **Joulvo Gym** names and logo, and the earlier **KINETIQ** and **Kinetiq Gym** ones, are not licensed: only the
maker sells kits and machines under them. Details in [LICENSE.md](LICENSE.md).

**This is an untested prototype, not a finished exercise product.** Read [SAFETY.md](SAFETY.md).
