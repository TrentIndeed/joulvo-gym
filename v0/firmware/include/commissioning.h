#pragma once
#include "control_core.h"
#ifdef KINETIQ_V0_BENCH
#include "odrive_endpoints_v0.h"   // generated from the manifest of the owner's ODrive Pro (0.6.12-1, 4.4.58)
#else
#include "odrive_endpoints.h"
#endif
#include "advanced_core.h"

// This is deliberately NOT a motor-ready configuration. Replace zero values only
// after measuring the built rig and recording the commissioning checks in README.
// Neither a UI request nor a Pi config file can change these limits.
namespace commissioning {
constexpr uint8_t NODE_ID=0;
constexpr uint32_t CAN_BITRATE=250000;
constexpr uint8_t STOP_LOOP_PIN=2; // NC auxiliary contact to GND; open = stop.
// Pin 3 is unused. There is no reference button (owner, Nov 10, 2026): Find zero reels
// the cable in until the knot and carabiner stall at the exit, and that sets the zero.
constexpr uint16_t WATCHDOG_ENABLE_ENDPOINT=odrive_endpoints::watchdogEnable;
constexpr uint16_t WATCHDOG_TIMEOUT_ENDPOINT=odrive_endpoints::watchdogTimeout;
// Advanced modes require separate measured commissioning, not just the v1 flag.
constexpr bool ADVANCED_COMMISSIONED=false;
constexpr uint16_t ADVANCED_MODE_MASK=0; // bit0 Weight through bit8 Sled
constexpr float ADVANCED_MAX_POWER_W=0; // actuator and regenerative limits
// No calibrated force-input driver exists in this hardware profile. Do not
// advertise or actuate isometric testing from torque-derived force estimates.
constexpr uint16_t ADVANCED_HARDWARE_MODE_MASK=ADVANCED_MODE_MASK&~(1u<<4);
#ifdef KINETIQ_V0_BENCH
// The owner's V0 on the bench, 10 lb at most (owner, November 24, 2026: "make a 10 lb limit in the app, but i want to be able to change
// resistance or force curve with the touch screen", and in the same talk: run without the motor sensor and the stop switch at 10 lb).
// Measured that night over CAN: payout is negative, both calibrations saved, 3 lb held for 16 s, 38.2 V. Off = Stop on the screen, the drive's
// own cut-off, pack B's plug. Built only by the v0_bench environment; the default build stays locked.
// 0.3.0: let go (November 25, 2026). 0.3.1: Find zero pulls up to 7 lb, was 4 (November 26, 2026, owner: "find zero isnt working because
// theres too much friction, up the resistance for that"; at 4 lb the drum stuck and it set the zero where the rope was).
// 0.3.2: the developer setting for Find zero's pull (op home_force, 1 to 10 lb; telemetry homeForceLb), the same evening.
// 0.4.0: every limit 20 lb (sets, the return, Find zero's setting) and Find zero may reel in the whole rope (owner, November 26, 2026:
// "all software limits up to 20 lb and find zero should allow full reel in"). Still no motor sensor and no stop switch.
// 0.4.1: telemetry leaves 512 bytes of the USB buffer free, so a reply is never dropped (Nov 27, 2026: a dropped reply cut the pull mid-set).
// 0.4.2: the USB send buffer 16 KB, was 4 KB, with 0.4.1's 512-byte reserve for replies; telemetry stays 50 a second (owner, Nov 27, 2026: "keep 50 just lower the dropped rate error").
constexpr const char* FIRMWARE="0.4.2-v0-bench-20lb-letgo";
inline kinetiq::Limits limits() {
  kinetiq::Limits l;
  l.commissioned=true;l.homingEnabled=true;
  l.motorThermistor=false;l.stopLoop=false;
  l.radiusM=0.01746f;                        // 1-1/4 in drum plus rope radius
  l.maxForceLb=20;l.testingMaxForceLb=20;l.forceCalibrationScale=1;   // 20 since Nov 26 (was 10)
  l.maxTorqueNm=1.65f;                       // 20 lb is 1.553 N.m (was 0.95 for 10 lb and the 12 lb return)
  l.returnPullLb=20;                         // owner, Nov 24: only while the rope comes in, to make up for friction; held to the 20 lb (was 12)
  l.maxTravelM=3.0f;l.travelUncalibratedM=1.6f; // the most the rope end may be set to and Find zero may reel in (was 2.2), and the most until it is set
  l.maxSpeedMps=1.2f;l.letGoStartMps=0.5f;l.letGoEndMps=0.9f;
  l.letGoMassKg=2.2f;                        // rotor and drum at the rope's radius (estimate: 1.6 to 2.6 kg) with a handle. To be measured on the bench
  l.minVoltage=33;l.maxVoltage=43.5f;l.maxMotorC=70;l.maxFetC=70;
  l.payoutSign=-1;l.rampLbPerSecond=3;l.quickLbPerSecond=40;
  l.frictionShare=0.75f;                     // of what Find zero measures; the rest is left so it can never push by itself
  l.insideZeroM=0.04f;                       // Nov 24: the carabiner went 11 mm past the zero coming home at 0.33 m/s
  // Find zero: 4 cm/s, the drive's torque capped at 7 lb of rope (0.54 N.m). "The rope did not move" now needs 6 lb of push with no motion.
  l.homeByVelocity=true;l.homeForceMaxLb=7;l.homeSpeedMps=0.04f;l.homeStartStillMps=0.02f;
  return l;
}
#else
constexpr const char* FIRMWARE="0.1.0";
inline kinetiq::Limits limits() {
  kinetiq::Limits l;
  // First pull on the owner's printed build (1-1/4 in drum, two Thunder Power 5S packs in series: 10S, 35 to 42 V). Proposed Nov 6, pack changed Nov 23, with the owner's OK. Estimates, not measured.
  // STILL LOCKED: set commissioned=true and payoutSign only after: (1) odrivetool shows the firmware odrive_endpoints.h was generated for, (2) the payout sign is read by turning the drum by hand, (3) the motor thermistor is confirmed.
  l.commissioned=false;
  l.radiusM=0.01746f; // Effective cable pitch radius, single layer only: 1-1/4 in drum plus rope radius, from the build notes.
  l.maxForceLb=3;l.testingMaxForceLb=3; // Initial bench ceiling, not a measured rating.
  l.forceCalibrationScale=1; // Replace only from reviewed scale calibration; never from a browser command.
  l.homingEnabled=false; // Find zero. It is the only way to set the zero, so arming needs it too. Enable only after the direction, stop-loop and speed checks.
  l.maxTorqueNm=0.30f;l.maxTravelM=0.8f;l.maxSpeedMps=0.5f; // 3 lb is 0.233 N.m on this drum. About 1 m of rope is wound for the first pull. A slow speed trip.
  l.minVoltage=33;l.maxVoltage=43.5f;l.maxMotorC=70;l.maxFetC=80; // 10S LiPo: 42 V full, 33 V is 3.3 V a cell. Inside the ODrive's own trips (30 and 44.5 V) from the battery study: calculated, not bench-tested. Temperatures are cautious guesses.
  l.payoutSign=0;/* +1 or -1: read it from odrv0.axis0.pos_estimate while pulling rope out by hand */l.rampLbPerSecond=1; // Gentle initial test ramp, including advanced modes.
  return l;
}
#endif
inline kinetiq::advanced::Bounds advancedBounds(){
  const auto l=limits();kinetiq::advanced::Bounds b;
  b.commissioned=ADVANCED_COMMISSIONED&&l.valid();b.modeMask=ADVANCED_HARDWARE_MODE_MASK;
  b.maxForceN=std::min(l.maxForceLb,l.testingMaxForceLb)*kinetiq::NEWTONS_PER_LB;b.maxTravelM=l.maxTravelM;
  b.maxSpeedMps=l.maxSpeedMps;b.rampNPerS=l.rampLbPerSecond*kinetiq::NEWTONS_PER_LB;
  b.maxPowerW=ADVANCED_MAX_POWER_W;return b;
}
}
