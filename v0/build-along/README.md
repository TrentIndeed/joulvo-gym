# V0 build-along pages

> ## Not recommended to build
>
> V0 is a stopped prototype. **Nothing in it is load-tested; every rating is a design estimate.** These pages are a record of
> how V0's electronics were wired. **V1 is the version to wait for.**

Two step-by-step pages, each step with a voice, captions and a drawing, and a short 3D clip on the power steps. They are the
pages V0's wiring was built from at the bench. Each zip holds one folder that works offline.

| Download | What it covers | Steps |
|---|---|---|
| [V0_build_along_breadboard.zip](V0_build_along_breadboard.zip) | **Start here.** The control boards (Teensy, CAN board) on a breadboard on your desk, one cable per step, wired to the power parts in the unit: the CAN cable, the motor leads, the fuse block, the charge port, the ODrive's power, the two packs, the BMS and its balance harness, the screen and USB, power on, the BMS settings and charging. Sections marked "Later" add the 5 V regulator, the fan, the Pi's power, the power button, the motor temperature wire and battery status. | 117 steps in 23 sections, about 45 minutes of voice |
| [V0_build_along_electronics.zip](V0_build_along_electronics.zip) | The electronics build-along: the same wiring soldered into the unit (the Teensy's perfboard, the CAN board, the regulator board, mounting the boards, extending the motor leads, the screen), the same power and BMS steps and "Later" sections, then the enclosure chapter. | 218 steps in 30 sections, about 56 minutes of voice |

## How to open them

1. Download the zip from this folder on GitHub (open the file, then the download button).
2. Unzip it (on Windows: right-click, Extract All).
3. Open the folder and double-click `index.html`. It works offline in Chrome, Edge and Firefox on a computer. Turn the sound on.

Start waits for you at the end of each step; Autoplay plays straight through. The Menu lists every section and step, the
connector kit card and the soldering cards. The page remembers the last step you opened.

## What they don't cover

- **The steps end at the wiring checks.** The last power steps are plugging in, reading the voltage, the BMS settings and
  charging. There is no first-pull, motor setup or commissioning procedure in them, and nothing in them means the unit is ready
  to pull.
- The pictures in the electronics page's enclosure chapter (steps 159 to 218) show an older layout; those steps say so on screen.
  If a part sits differently, follow the words.
- In the BMS settings step the voice pauses where it read out the Bluetooth address of the board the page was made with. Pick
  your BMS by the address printed on its label.
- The pages wire a Teensy 4.0 as the controller. V0's last tests ran an ESP32-S3 in its place: its pins are in
  [../firmware/README.md](../firmware/README.md).
- The BMS wiring drawing shown in the BMS steps is JBD's own 10S drawing for its SP17S005 board. It belongs to JBD and is not
  covered by the licence below.

## Licence

Documentation, audio and clips: CC BY-SA 4.0 (see [../LICENSES.md](../LICENSES.md)).
