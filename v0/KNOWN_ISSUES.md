# V0 known issues

> **Not recommended to build.** V0 was stopped on November 27, 2026. **Nothing here is load-tested; every rating is a design
> estimate.** Every printed part was a fit test: printed in PLA or PETG at 15 % infill to check that the parts go together, never
> to carry a workout. V1 is the design going forward.

## Why V0 was stopped

V0 reached 10 lb sets on the bench, and then it was stopped. In the maker's words, the design was "too much trouble to get the
wires and everything connected ... because the wires and circuit boards are either mounted on the enclosure or the wires are not
completely separated from the moving parts, which is the main thing that made the assembly very difficult."

The last set, on November 27, ended in a fault that dropped the motor's pull to zero in the middle of a rep, and the maker fell
back. Both are below, with everything else the build found.

## 1. Wiring and the enclosure (the reason V0 stopped)

- **Boards mounted on the enclosure.** The Raspberry Pi hangs from the left cover's ceiling, the screen is in the left cover, the
  BMS was meant for the right cover's ceiling, and the controller, CAN and regulator boards stand on a plate at the front. Every
  cover that comes off pulls wires with it, and every fix meant opening the box again.
- **Wires not separated from the moving parts.** The motor leads run along the floor under the drum to the ODrive, and the other
  wires share the space with the drum, the gears, the lead screw and the traveller. When the covers were pressed on, the wires
  pushed on the gears and nothing could turn.
- **No room planned for the two inline fuse holders** (3 A for the regulator, 10 A for the charge port) or their wire bends. The
  fan was taken out to make room, and the covers still did not close fully.
- **The B- lever nut had no place inside** (the only spot was a blind tuck 1.7 mm from the ODrive's connectors), so it and the
  BMS stayed outside the unit on cardboard.
- **The ODrive's USB cannot be reached** in the unit (the lead screw's holder is about 5 mm in front of it): it had to be set up
  over CAN.
- **The motor's 3 leads are too short** to reach the ODrive and had to be extended with soldered joints. The motor's 6-wire sensor
  plug was never identified.
- **The model's wiring differs from what was built** (the model draws one B- and one C- lead, EC5 plugs on every pack lead,
  balance leads straight into the BMS, 16 AWG charge leads). [WIRING.md](WIRING.md) is what was built.
- The plan for V1: an electronics bay, with the cables kept apart from everything that moves.

## 2. The fault that dropped the pull mid-set

- **What happened:** November 27, a 10 lb set. On the start of the next pull the app reported "Serial acknowledgment timeout" and
  the motor's pull went from 10 lb to 0 in an instant, with the rope 0.23 m out and moving. The maker fell back.
- **Why, as far as it was found:** the Pi had been short of power (it reported under-voltage and throttling), the controller (the
  ESP32-S3 stand-in) was powered from the Pi's USB, and the controller's program dropped a reply when its USB buffer was full.
  The app waited 0.35 s, called the link dead and cut the motor. Software changes for the dropped reply were written the same
  night; the Pi's power is a wiring problem (section 3).
- **The lesson:** a fault must not snap the pull to zero mid-rep; it should ease it off. A pull that disappears can throw you.
  V0 has no hardware stop: the off is pulling pack B's plug, with the rope still.

## 3. The Pi's 5 V on push-on leads

- The Pi took its 5 V from the regulator through thin push-on jumpers on its header pins 2 and 6. The voltage dipped again and
  again (7 or more dips of 4-18 s in one night, each one dropping the Pi's Wi-Fi), the Pi rebooted itself at least twice, and
  later it reported under-voltage even idle and disarmed.
- Fix: short, thick, soldered leads or a locking connector, and measure the voltage at the Pi's pins at a 3 A draw. Nothing
  protects the Pi on its header pins.

## 4. The controller board

- **The Teensy 4.0 worked loose on its pin sockets.** Each time it moved, its CAN messages stopped (the ODrive kept talking but
  the Teensy's questions never arrived), it dropped off USB and restarted 12 times in 7 minutes. After it was re-seated its 3.3 V
  pin read 0 V, and across 3.3 V and ground it measured 9.9 ohm: it was dead. Cause not known (a pin off by one on the sockets, a
  short on the board, or damage).
- **The stand-in:** an ESP32-S3 development board on a perfboard with plain wires. Soldering wires to pins behind the perfboard
  was the hard part.
- A board that plugs into sockets needs something holding it down: a clamp, a screw strap, or solder.

## 5. The pull felt weaker than its setting (cause unknown)

- Measured with a crane scale at a 10 lb setting: about 7 lb to pull out and 2.5, then 1.6 lb coming back in. After the drive's
  torque setting was raised by calibration, about 8 lb out and 4 lb back. Earlier, at 5 lb, the way back felt clearly lighter than
  the way out.
- The motor is the 50 Kv version, and the drive's torque constant (8.27 / 50 Kv, 0.1654 N·m/A) was right, so the setting was put
  back. **The cause of the shortfall was not found.** Candidates: friction in the printed drivetrain (about 2-3 lb measured at
  the rope; the printed gears rub), the off-centre encoder magnet, and the app's ease-off as the rope comes in.
- Raising the drive's torque constant to make 10 lb "feel like 10" is a fudge: if the real cause goes away, the pull can jump far
  above the setting.

## 6. Encoder calibration and the magnet

- The encoder magnet glued to the drum shaft sat a little off centre. The ODrive's normal encoder calibration (about 1 turn)
  failed with "pole pairs do not match"; a longer scan (about 3 turns) passed. Before that, the drive reported torque but the
  motor made almost none: no motion at 2.7 A, where on an earlier day it broke loose at about 1.5 A.
- The magnet glued straight on the shaft end sits about 2.5 mm from the ODrive's sensor (ODrive: 0.5-3 mm works, 1 mm is ideal).
  An earlier bracket put the board so close the magnet nearly rubbed it; bracket v6 holds it about 2 mm further away.

## 7. Printed gears, frame flex and friction

- The level-wind's printed gears (27T and 15T, module 2.36, PETG, 1.0 mm backlash on purpose) rub and make a lot of noise, and
  add friction that makes the pull less smooth.
- Gear history: the first fine-tooth gears (81T / 45T, module 0.79) had zero clearance on their bores and could not hold their mesh
  in a printed frame. The frame flexes 2-3 mm: the gears had to be pressed about 2 mm into mesh. Big-tooth gears, then printed
  split-clamp gears (which did not work), then gears with captive nuts on drilled-out goBILDA hubs, plus a printed gear tie to hold
  the drum and the lead screw apart at the right distance. Four-bolt patterns into brass inserts could not be fitted: bolts
  through threaded hubs into inserts bind.
- The drivetrain needs about 3 lb at the rope to move, so the app's find-zero pull (first 4 lb) stalled; it had to be raised.
- The aluminium clamp coupling between the motor and the drum shaft has no torque rating; it is estimated to slip somewhere around
  30-50 lb.

## 8. Print tolerances and fits

Printed holes came out smaller than drawn, and big ones more so. Fits that failed and their fixes (all in the shipped parts):

- Drum bore Ø12.1 on the 12 mm shaft: would not go on (now Ø12.4 with chamfers).
- 6001 bearing seats Ø28.2 for the 28 mm bearing: too tight (now Ø28.45 with lead-ins).
- Exit housing seats for the 68 mm 16008 bearings: Ø68.0 would not take them, Ø68.45 was still too tight (now Ø68.8, +0.8 mm).
- The MR128ZZ seat at Ø12.45 was too loose (one wrap of masking tape held it); later seats use 3 small crush ribs.
- Rope holes Ø4.5 too small for the 3.2 mm rope (the drum now uses a rope maze).
- Shoulder-bolt holes Ø6.2 and pulley axle holes Ø12.2 too tight (now part + 0.45 mm).
- Rule that came out of it: printed holes for bought round parts at the part + 0.45 mm with lead-ins, and + 0.8 mm over about
  Ø40; printed shafts into a bearing 0.3-0.4 mm under.
- Hand fixes still needed on the final parts are listed per part in [printed-parts/README.md](printed-parts/README.md).

## 9. Thin and weak printed parts that broke

- The traveller frame was printed as two separate pieces (a wall stopped 0.9 mm short) and broke when handled; v2 and later are
  one piece with two 5 mm walls. Its carriage-screw counterbores broke out of its edges (v3 closed them).
- The left cover's 0.1 mm strip under the screen window and its 2.5 mm vent ribs broke (v2).
- The WAGO bracket's 1.5 mm shelf snapped at its root (v2: 3 mm with a fillet, printed on its side).
- The front board plate snapped: it stood on a 4 mm ledge cut through by its insert holes (v3: 6 mm, built-in standoffs, an L foot,
  gussets).
- The ODrive bracket's foot broke off when its supports were pulled (v6 prints with no supports).
- The exit's rail caps (0.15 mm under their screw heads), front retainer (countersinks deeper than its 1.2 mm), rear retainer
  (0.24 mm under its screw heads), the latch's finger bar and service lid, and the trigger link and slider were too thin (all
  replaced by later versions, or by the 10 lb test mount).
- Print files that were several loose bodies: the screen frame (4 islands) and the rear I/O panel (pieces on 0.2 mm bridges).
- The battery-end piece's file has one 0.1 mm knife edge (in the original CAD); it printed fine.

## 10. The rope path

- The rope caught in the slits above and below the roller stacks; small printed rope guides ("volcanoes") between each pair of
  rollers fixed it. The traveller's bottom guide stands 1.0-1.3 mm into the rope's drawn path; in use it caused no trouble.
- The traveller did not reach the drum's first wrap; the left screw-end holder (L1b) gave it 25.6 mm more travel. Its round boss
  had to be filed to clear the left cover's screen mount.
- The rope's end is held by a stopper knot in a maze on the drum flange under a clamp plate. Dead wraps on the drum are kept but
  never counted on to hold the load.

## 11. The battery bay and the fuse block

- The Thunder Power packs are 5-7 mm taller at their lead end than the bay was drawn for, mostly on top; they sit tight under the
  lead-end strap. A right side with that strap 7 mm higher was drawn but never printed.
- With ODrive bracket v5/v6, the ODrive's terminal block stands 1.2 mm into the space drawn for the packs (drawn 43 mm wide, the
  maker's estimate): check the packs' real width.
- The packs once ramped up in the bay with no pad under them: a foam pad goes under pack A.
- The Blue Sea 5191's stud is about 6.5 mm taller than drawn, and the block sits slanted: the fan sat about 1 mm from the stud.
- The fuse block's battery-end bolt is live and its tip is flush with the unit's underside: cover the pocket (2 mm foam and two
  layers of tape) and never set the unit on metal.

## 12. The screen

- The touch screen seemed dead for days: the touch selector switch on its back was on I2C. It must be on USB (then replug its
  USB-C).
- The screen's USB-C socket faces up with about 12 mm of room under the left cover: a right-angle USB-C plug needs 25-33 mm and
  does not fit. An up-angled flat (FPC) cable does.
- The left screen screw's head sits under the edge of a bezel that only exists in the CAD (there is no bezel part).

## 13. The rack mount

- The printed version of the metal design's spring-latch rack mount was judged too weak: its small latch pin would break under
  load. On November 24 it was replaced by a plain printed mount for a 10 lb test, pulled only straight out or up.
- V0's frame is weakest at the front ends of the 3 ribs inside, where they meet the base: never pull down at the front.

## 14. Other things found

- The frame has two motor bolt patterns; the APS 8072S uses the 4 diagonal holes (56 mm). M5 x 14 screws get only about 4.6 mm of
  thread in the motor; M5 x 16 is better, nothing longer (8 mm before the windings).
- The goBILDA hubs' threaded holes had to be drilled through to 3/16 in so their bolts pull into nuts or inserts instead of binding.
- Only 2 of the battery-end piece's 3 lap screws can go in (the step wall overhangs the third head).
- The traveller's carriage screws are tight in their counterbores and the shoulder holes droop shut when printed: clear them by hand.
- The right bearing holder's socket-head bolts pass 0.76 mm from the drum's flange (button heads give 2.1 mm).
- Current ratings were not checked for heavy sets: the lever nuts and the ODrive's terminal block are 30 A UL parts; the 40 A fuse
  protects the wire, not them.

## 15. Never done on V0

- No motor temperature sensor (the motor lists hall sensors and no temperature sensor).
- The BMS never went into the right cover; its power button did nothing (the BMS's switch setting stayed off).
- No load test of any kind, and no check of regen at higher force (if the BMS opens or the plug is pulled while the rope runs out,
  the bus voltage can rise).
- The control software and firmware stayed at bench limits (10-20 lb), never commissioned for general use; they are in
  [firmware/](firmware/) and [pi-app/](pi-app/) as they ran.
