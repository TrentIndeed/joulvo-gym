# V0 in Onshape: how to set up the public document

> V0 is a stopped prototype, not load-tested, and not recommended to build. V1 is the version to wait for.

This page is for the maker: the steps to put [`V0_full_assembly.step`](V0_full_assembly.step) into a public Onshape document, so
anyone can open V0 in a browser without installing anything. Onshape (onshape.com) runs in the browser, and a document can be
shared publicly by link.

**Link:** https://cad.onshape.com/documents/5fc0a6c68ebba410275914a4/w/45bd1a47cc913affe6380898/e/d7b9dd8ff2ab1543b532f56c (public; set up on November 30, 2026 from a slimmer copy of `V0_full_assembly.step`: the same solids and part names, without face colours or p-curves, so it fit the browser upload. Onshape gives each imported group its own colour. Updated the same day to the round stand-ins: the imported file was updated in place, then the bought-parts group was imported on its own and swapped in with Replace instance, so the link did not change.)

## What the file holds

- Every printed part of V0 in its place, named after its file in [`../printed-parts/`](../printed-parts/) and grouped like that
  folder's README (chassis, enclosure, drum, level-wind, exit swivel, electronics mounts, rack mount, battery pads). The two parts
  used twice (the cheek nut keeper and the battery hold-down pad) are in twice.
- The main bought parts as plain see-through stand-ins named `PLACEHOLDER_...` at the places the CAD model gives them: a cylinder
  (with its bore) for each round part (bearings, rollers, pulleys, axles, the shaft, the lead screw, hubs, the coupling, the
  collar, the T8 nut, the magnet and the motor) and a box for the rest. They are not the makers' CAD: [`../VENDOR_CAD.md`](../VENDOR_CAD.md) says where each maker publishes its own.
- 91 solids in all (44 printed, 47 stand-ins), in millimetres, in the unit's coordinates: x to the right, y to the back, z up.
- About 22 MB.

## Steps

1. Sign in to Onshape with the project's account. (On Onshape's free plan every document is public; on a paid plan you choose.)
2. On the Documents page, use **Create > Import files** (or the **Import** button) and pick `V0_full_assembly.step` from a local
   copy of this repository.
3. In the import options, keep the default of a new document, and keep the assembly as an assembly (do not flatten it into one
   Part Studio), so the named groups and parts carry over.
4. Wait for the translation to finish. The document then has an Assembly tab with the parts in place and Part Studio tabs with
   the solids.
5. Units: the STEP file carries millimetres, so the sizes come in right. To show millimetres in the document, open the document
   menu and set **Workspace units** to millimetre.
6. Rename the document to something like "Joulvo Gym V0 (stopped prototype, not recommended to build)".
7. In the document's properties, put this text in the description:

   > Joulvo Gym V0, the 3D-printed prototype, stopped on November 27, 2026. Not load-tested; not recommended to build: V1 is the
   > version to wait for. Printed parts: CERN-OHL-S-2.0. The parts named PLACEHOLDER are plain stand-ins for bought parts, not their makers' CAD.
   > Files, build notes and known issues: https://github.com/TrentIndeed/joulvo-gym/tree/main/v0

8. Share it publicly: **Share**, then turn on **Make public** (on the free plan it already is). Check the link in a private browser
   window, signed out: the assembly should open read-only.
9. Copy the document's link and paste it into the three places named at the top of this page, in place of "coming".

## Checks after import

- The part count in the assembly's instance list is 91.
- `cover_left_v2` and `cover_right_v2` hide to show the drum, the level-wind and the electronics mounts inside.
- No part name contains anything other than the release's file names and the `PLACEHOLDER_` stand-ins.

The same parts are also in [`V0_assembly_with_placeholders.glb`](V0_assembly_with_placeholders.glb) for viewers that open glTF,
and each printed part is a separate STEP and STL in [`../printed-parts/`](../printed-parts/).
