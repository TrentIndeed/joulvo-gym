# Licences for this folder

Copyright (c) 2026 the maker of Joulvo Gym. The full licence texts are in [LICENSES/](LICENSES/), copied unchanged from the
project's repository.

| What | Licence | Full text |
|---|---|---|
| Hardware design: `printed-parts/` (STL, STEP and the DXF sections in `printed-parts/dxf/`), `print-plates/` (3MF), `assembly/` (STEP, GLB, picture), `made-parts/`, `BOM.md`, `bom.csv` | CERN Open Hardware Licence v2, Strongly Reciprocal (CERN-OHL-S-2.0) | [LICENSES/CERN-OHL-S-2.0.txt](LICENSES/CERN-OHL-S-2.0.txt) |
| Documentation and images: `README.md`, `BUILD.md`, `WIRING.md`, `KNOWN_ISSUES.md`, `VENDOR_CAD.md`, `VERIFY_REPORT.md`, `LICENSES.md`, `manifest.json`, `docs/` (the figures), `build-along/` (the pages, their audio, clips and drawings), `assembly/ONSHAPE.md` | Creative Commons Attribution-ShareAlike 4.0 International (CC BY-SA 4.0) | [LICENSES/CC-BY-SA-4.0.txt](LICENSES/CC-BY-SA-4.0.txt) |
| Software: `firmware/` (the ESP32-S3 bench firmware) and `pi-app/` (the Raspberry Pi app), with the scripts in them | GNU General Public License v3.0 (GPL-3.0) | [LICENSES/GPL-3.0.txt](LICENSES/GPL-3.0.txt) |

The firmware and the Pi app are the bench versions V0 ran, not commissioned for general use. The prebuilt firmware image in
`firmware/prebuilt/` also holds libraries under their own licences (LGPL-2.1, Apache-2.0, MIT): see `firmware/prebuilt/NOTICES.md`. The fonts bundled with the Pi app
keep their own licence (SIL Open Font License, its text beside them).

**Names and logo:** Joulvo, Joulvo Gym and the Joulvo logo are not licensed by any of the above. See the repository's
`LICENSE.md` for what you may and may not do with them.

**JBD's drawing:** the BMS wiring drawing shown in the build-alongs' BMS steps is JBD's own 10S drawing for its SP17S005 board. It belongs to JBD and is not covered by these licences.

**Supplier parts:** the bought parts (motor, motor controller, boards, screen, bearings, hubs, couplings, connectors, fuses, fan,
packs) belong to their makers. Their CAD is not in this folder and is not covered by these licences: see
[VENDOR_CAD.md](VENDOR_CAD.md).

**No warranty:** as the licences state, everything here is provided as is, without any warranty. V0 is an untested, stopped
prototype, not an exercise product. Nothing here is load-tested; every rating is a design estimate.
