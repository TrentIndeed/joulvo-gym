> **Read this first (V0 release, November 30, 2026).** This page was written for the locked default firmware build (3 lb ceiling,
> Find zero at 0.5 lb, a Teensy 4.0). V0 ran the bench build instead: 20 lb, Find zero by the drive's speed control at 4 cm/s with up to
> 7 lb of pull (1 to 20 lb with the developer setting), on an ESP32-S3 in place of the Teensy. Its limits are in
> [../../firmware/README.md](../../firmware/README.md). Paths below such as `firmware/include/...` are `../firmware/include/...` in this
> release. The setup page (`web/setup.html`) and the calibration steps are as described.

# Low-force setup and calibration — November 2, 2026

**November 10 update (owner's decision):** there is no reference button. "I let the
cable reel in and once the cable knot and carabiner hit the fairlead exit it will create
some resistance marking the zero." Find zero now sets the zero from that stall; the
held-button confirm step is gone and Teensy pin 3 is unused. See
[Find zero](#find-zero-the-cable-zero-without-a-button) below. The 3 lb ceiling and the
commissioning lock are unchanged. No firmware was flashed and no motor was run.

Owner direction: first testing must be only a few pounds; find the cable end
at the fairlead; choose exercise engagement length; provide spotter options;
calibrate estimated cable resistance with an external crane scale.

Open [initial setup](http://127.0.0.1:8767/setup.html), also linked from Training
Settings. No firmware was flashed and no motor was exercised in this update.

## Initial force envelope

- New active profile: 2 lb, return setting 1 lb, personal limit 3 lb, quick
  weights 1/2/3 lb. The migration saves the previous active profile/preferences
  separately and preserves plans, sessions and history.
- Teensy `Limits.testingMaxForceLb` defaults to 3 lb independently of the
  maximum motor capability. Both original and advanced controllers clamp to it.
  The physical Pi transport also caps at 3 lb. Browser preferences cannot lift
  either physical ceiling. Higher simulation settings require an explicit
  personal-limit change and do not change hardware limits.
- Initial compiled training ramp is 1 lb/s. All geometry, direction, voltage,
  temperature and torque commissioning requirements still apply; the supplied
  firmware is disabled. This is an estimated force ceiling, not a measured
  physical limit. Current/torque conversion must itself be checked at low load.

## Find zero: the cable zero without a button

Cable zeroing is separate from motor calibration and force calibration. There is no
reference button and no held button (owner, November 10, 2026); pin 3 is unused. Find
zero (`home`) is the only way to set the zero, and Start needs a zero.

**On the screen.** Training → **Find zero** on the built-in display (also on the setup
page, the phone's Cable zero panel and the studio's banner). Before a zero exists the
status line says "No zero yet", the top bar says NO ZERO and **Start stays disabled**.
Chosen flow: Start stays disabled until zeroed, rather than Start running Find zero and
then arming, so a set never begins straight out of a motor move. Press Find zero: the
button reads "Finding zero…", the line shows the reeled-in distance, and Stop works as
always. When the stall sets the zero the line says "Zero set at the exit", the motor is
at zero torque and idle, and Start is enabled. Screens:
[needed](find-zero-1-needed.png) · [reeling](find-zero-2-reeling.png) ·
[set](find-zero-3-set.png) (simulation, 480 × 480).

**Before pressing it.** Clear the cable path, take any weight off the handle, and bring
the carabiner within about half a metre of the exit. If it is already against the exit,
pull out about 10 cm: Find zero must see the cable move in.

**What the MCU does** (limits in one place: `homing` in `firmware/include/control_core.h`).
Find zero starts only from an explicit request, while disarmed, idle, still (5 mm/s),
with fresh feedback, a closed stop loop and no unfinished set. It takes the same control
lease as a set. The cable reels in at up to 0.5 lb (never above the 3 lb ceiling),
rising 0.5 lb/s; the force drops to zero whenever the cable moves in faster than
0.02 m/s. This is torque throttling, not a qualified velocity controller or a
guaranteed impact-speed bound. After at least 5 mm of inward travel, when the drum stays
below 2 mm/s for 0.3 s at the full homing force, the knot and carabiner are taken to be
against the exit: that position becomes zero, counters reset, then zero torque and IDLE.

It ends in a fault, never a silent zero, on: 30 s time limit, 0.5 m (or commissioned
travel if shorter), no inward travel within 3 s, paying out 5 mm, over 0.05 m/s, stop
loop open, stale feedback, a drive fault or the drive leaving closed loop, lost host
heartbeat or screen lease, voltage, temperature or encoder jump. The screens show the
homing faults in plain words. A reboot or any fault clears the zero; a normal Stop keeps
it.

**The limit of this method.** A snag part-way along the travel that holds against the
homing force looks the same as the exit. What the code does about it: the force is low
(0.5 lb); the zero is never kept across a boot or a fault, so it is found fresh each
time; Find zero faults on its travel and time limits; and if a zero was set short, the
cable going 10 mm inside it during a set trips `travel_limit` and clears it. The motor
stops pulling at the zero, so a short zero may also just show as the cable not coming
all the way home: if the carabiner is not at the exit after Find zero, clear the snag and
Find zero again.

`homingEnabled` stays `false` in the shipped commissioning file. After the direction,
stop-loop, release and low-force motion checks, a commissioned build must enable it,
since without Find zero nothing can arm.

The stop loop is still firmware-monitored; this does not establish an independent
hardwired emergency-stop chain. Zero torque is not a mechanical brake.

## Exercise engagement and spotter behavior

`startM` is now labeled Resistance engagement offset. Enter it in the profile,
or capture fresh, stationary, referenced encoder position while disarmed. This
does not redefine physical zero. The existing movement-span plus offset check
remains, including the MCU's commissioned travel bound.

The non-isometric profile feathers the requested exercise force over 40 mm after
the start position, followed by its force slew limit. Optional accessory support
is separate and can request tension below exercise start; use zero for slack.
During a return, slew limiting can briefly retain force as the position crosses
the exercise offset; physical zero always unloads immediately.

Existing behaviors are exposed, not claimed newly invented:

- Spotter assistance (`assistAfterS`): after a stationary stall away from the
  starting region, reduce requested resistance toward 20% over two seconds.
  Motion clears the stall, and resistance recovers through its configured ramp.
  This cannot distinguish a deliberate isometric pause from failure.
- Auto-load: stable positioning before loading after an explicit set start.
- Stationary auto-unload and immediate stop/unload.
- Slip response: fast loaded retraction unloads and stops; no qualified catch.
- Nine engines: Weight, Band, Damper, Isokinetic, Isometric, Custom, Row, Ski,
  Sled; independent return, eccentric, chains/inverse chains, Mountain and curves.
  Isometric hardware still requires actual calibrated force sensing. All modes
  retain their existing commissioning masks and unverified-parity disclosures.

## One-time external-scale workflow

Use a sufficiently fine-resolution, zeroed inline scale in a supported test
fixture. A high-capacity crane scale may not resolve the initial low loads.
Enter at least two stable readings at each of three commanded loads spanning
at least 1 lb, all within 0.5–3 lb. Suggested initial commands: 0.5, 1 and 2 lb.
Use the steady actual command after ramp/position feathering, not an unrealized
setpoint. Stop/finish all sets before recording; the calibration form never arms
the motor. Records include rig, winding/drum revision, scale identity/resolution,
currently compiled correction, readings and date, and persist in local SQLite.

The fit is through zero: `measured = slope * commanded`. Proposed correction is
`currently_compiled_scale / slope`. Require adequate scale resolution, repeated
levels, no more than 10% relative residual and a correction between 0.5 and 1.5.
Out-of-range evidence is rejected for inspection, not extrapolated silently.
The output is **recorded-pending-independent-check**, never automatically applied.

Apply the reviewed proposed value to `forceCalibrationScale` in
`firmware/include/commissioning.h`, rebuild the disabled/commissioned firmware as
appropriate, and independently recheck low-load tension. The Teensy uses this
factor in both normal and homing force-to-torque conversion. It is deliberately
not a browser-writable live motor gain. No automatic firmware flashing is added.
Raising the 3 lb ceiling is a separate measured commissioning step in firmware
and Pi service, not an effect of saving scale readings.

Normally this is setup work, not a per-workout step. Recheck after changes to
motor/controller calibration, winding radius, cable/layers or force settings.
It characterizes only the recorded static low-load range. It does not establish
high-load accuracy, dynamic tension, thermal duty, or a live cable-force sensor.

## Validation

November 10 (Find zero without a button):

- 73 Python tests pass (11 new): start refused until zeroed (legacy and v2, simulation
  and hardware), simulated stall sets the zero then idles, lease loss and Stop during
  Find zero leave no zero, a fault clears the zero, no manual zero, MCU homing faults
  shown in plain words, stale feedback during Find zero faults.
- Native C++: 195 original + 209 advanced + 512 setup assertions pass. The setup set
  covers the stall marking the zero (position 0, zero torque, idle), the full-force
  requirement, time limit, maximum travel (0.5 m and a shorter commissioned travel), no
  motion, wrong direction, overspeed, stop loop, stale feedback, drive fault, arm refused
  until zeroed, homing force at or below the ceiling, and `travel_limit` after a zero set
  short. Three deliberate code mutations were each caught. 4050 cross-profile vectors
  and 3 endpoint tests pass.
- 14 JavaScript tests pass; the Teensy 4.0 firmware compiles (11 s, no new warnings).
- `tools/check_setup_browser.py` passes in isolated Chrome: Find zero on the 480 × 480
  display, Start disabled until the zero then a set started, stopped and saved; the
  phone and studio gate Start the same way. Its waits now use Playwright `expect`
  because string polling is blocked by the pages' CSP.

November 2:

- 62 Python tests pass, including low defaults, calibration rejection/fit,
  start capture, hardware cap and cross-version homing/training exclusion.
- Native C++: 196 original + 209 advanced + 737 setup assertions pass. New cases
  cover disabled defaults, cap enforcement, correction validity, home candidate
  without auto-zero, no-motion/direction/speed/timeout/button/communication stops.
- 13 existing JavaScript tests pass; both changed scripts pass syntax checks.
- Teensy 4.0 firmware compiles; existing vendor-library warnings remain.
- Isolated Chrome UI check passes at desktop and 480x480, including successful
  scale record, coarse-scale rejection, simulation-disabled physical buttons,
  settings link, no horizontal overflow and no browser errors. Screenshot was
  visually inspected. Test evidence uses an in-memory database, never user history.

These are software checks; no cable contact, force accuracy, smoothness or
physical stopping-distance test has been performed.
