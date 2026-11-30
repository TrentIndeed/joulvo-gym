# APS application contract v1

Implementation root is `pi-app/` (the firmware is in `../firmware/`). Written November 1, 2026; what V0's copy added since is at the end.

## Pi HTTP API

Default listen 127.0.0.1:8767, transport simulation. Static `web/` at `/`.
GET `/api/state` -> state below; authenticated GET `/api/history` -> {sessions:[]};
authenticated GET `/api/plan` -> {exercises:[{name,sets,reps,restSeconds,loadLb}]};
GET `/api/bootstrap` -> {token} on loopback only. All POSTs require
`Authorization: Bearer <token>`, JSON content type, and same-origin when Origin
exists. For LAN use an explicitly configured pairing token entered by the user;
never expose bootstrap secrets to a remote address. The environment variable
`KINETIQ_PAIRING_TOKEN` must contain at least 24 characters for a LAN bind.

POST `/api/profile` with {mode,targetLb,returnMode,intensityPercent,travelM,repTarget}.
Modes: standard, eccentric, chain, band, reverse-chain. returnMode also same.
Limits: targetLb 0..100 (simulation UI design range, not a hardware rating),
intensityPercent 0..100, travelM .05..3, repTarget 0..100.
Configuration may change only while disarmed. POST `/api/command` with
{action,clientId}; actions start, home, keepalive, stop, reset. start acquires exclusive
control lease and arms/starts; keepalive every 400 ms, lease timeout 1500 ms.
start is refused (409, "Find zero first…") until a zero exists, in simulation and on
hardware; the MCU's own arm check stays the real guard.
`home` is **Find zero** (owner, November 10, 2026): there is no reference button and
no held button. Allowed only while disarmed with no unfinished set (legacy or v2). It
takes the same control lease as start (keepalive, stop from any client, lease loss
faults). The cable reels in at low force; when the knot and carabiner stall against the
exit, the MCU sets the zero, goes to zero torque and IDLE, and the service returns to
disarmed with no owner. Homing faults (time limit, travel limit, no motion, wrong
direction, overspeed, stop loop, stale feedback, drive fault) end in a fault with a
plain-words message and no zero. A reboot or any fault clears the zero. There is no
manual `zero` action: it returns 409. Find zero never starts from opening a page.
Stop is accepted from any authenticated client. Reset clears fault only when
device conditions permit; never restarts. POST `/api/finish` {clientId} stops,
persists the current set once, then resets counters. POST `/api/plan` saves plan.
All validation failures return JSON {error} with non-2xx status. No motor commands
are issued by merely opening a page or editing a plan. Never auto-resume.

State:
{protocol:1,transport:'simulation'|'serial',connected:boolean,
 state:'disarmed'|'arming'|'running'|'fault',fault:string|null,
 profile:{mode,targetLb,returnMode,intensityPercent,travelM,repTarget},
 telemetry:{time,positionM,velocityMps,forceLb,reps,averageRepM,peakVelocityMps,
 busVoltage,motorTempC,fetTempC},
 forceSource:'simulated'|'torque-estimate',session:{elapsedSeconds,workJ},
 limits:{maxForceLb,hardwareEnabled},owner:string|null,
 setup:{referenced,homing,homingEnabled,homeTravelM,feedbackFresh,fault}}
`setup.referenced` is true only from a fresh MCU sample (or the simulator) reporting a
zero. The v2 state carries the same `setup` object.

History session includes id, startedAt, finishedAt, durationSeconds, reps,
 profile, workJ, peakVelocityMps, averageRepM, transport, forceSource.
Keep simulation history visibly identified. No fabricated historical workouts.

## USB serial Pi -> Teensy (115200, newline delimited JSON)

Max line 1024 bytes. Each request has {v:1,seq:<uint32>,op,...}; monotonically
increasing seq per USB connection; handshake hello resets sequence only while
disarmed or faulted, preserving any fault. No embedded CR/newlines. Responses {v:1,type:'ack',seq,ok,error?}.
hello -> additionally {v:1,type:'hello',hardwareEnabled,firmware:'0.1.0'}.
configure carries `profile` above; `home` runs Find zero (no button input; the stall
at the exit sets the zero, then zero torque and IDLE); `zero` is rejected
(`zero_is_set_by_find_zero`); arm needs a zero and starts control after preflight, lease
refresh uses `heartbeat`; stop sends zero torque and IDLE; reset clears fault
only if physical conditions recovered, without auto-start. configure only idle.
Any stale host heartbeat (>750 ms), stale CAN feedback (>250 ms), non-finite
feedback, drive fault, travel/speed/voltage/temperature limit or open stop loop
latches fault and requests zero torque + IDLE. Arm requires fresh CAN data and
explicit commissioned firmware configuration. MCU runs force profile/control
at 1 kHz, CAN torque at 100 Hz, telemetry at 20 Hz. Hardware watchdog configured
on ODrive is required independently of software heartbeat.

Teensy telemetry: {v:1,type:'telemetry',state,fault,hardwareEnabled,maxForceLb,
 positionM,velocityMps,forceLb,reps,averageRepM,peakVelocityMps,busVoltage,
 motorTempC,fetTempC,time,homing,homingEnabled,homeTravelM,referenced,encoderFresh}. forceLb is commanded torque-derived estimate, not
measured rope force. Position uses commissioned encoder zero, radius and sign.
Safety configuration stays on MCU; Pi cannot raise limits or commission hardware.
Teensy 4.0 CAN1 TX22/RX23 via external 3.3V-compatible CAN transceiver.
No stepper: APS mechanism uses mechanically synchronized traverse in this scope.

## Responsibilities

`web/`: responsive Train, Live, Session, History from original phone generator;
`/touchscreen.html`: original arc/rep-travel display adapted to the same service.
`server/`: stdlib Python service, persistent SQLite plans/history, simulation,
serial adapter, auth/lease validation, tests; optional dependency pyserial.
`firmware/`: PlatformIO Teensy 4.0, portable tested safety/profile core, CANsimple
transport, commissioned configuration template with hardware disabled by default.
`deploy/`: Pi systemd and kiosk launch instructions. Root integrates/tests.

## Added in the copy that ran on V0 (November 24 to 27, 2026)

These are in this release's `server/`, `web/` and `../firmware/`; the sections above do not list them.

- Pi HTTP: POST `/api/adjust` {clientId, profile}: a new resistance or curve during a set, only from the screen that started it; travel and
  rep target stay. POST `/api/test-limit` {on: true} or {on: false, confirm: "turn-off-3lb-test-limit"} (the confirmation keeps its old
  name): the app's own test limit, 20 lb, on by default and stored; only between sets. With it off the app allows up to 200 lb, but it
  never goes over the `maxForceLb` the controller advertises (20 lb in the V0 bench firmware). POST `/api/home-force` {lb: 1..20}: Find
  zero's pull, a developer setting, trainer only, while stopped; the controller checks it again and forgets it at every restart.
- State: `limits` also carries testLimit, testLimitLb, appMaxLb; `setup` also carries homeNoTravel, homeForceLb, motorTorqueNm,
  encoderFresh.
- USB serial: lines up to 4096 bytes from the controller once its hello reports advancedCore 2 (1024 before); ops `adjust` {profile} and
  `home_force` {lb}; `feel`, `friction` and `rope_end` exist in the firmware but this app does not send them. A late heartbeat
  acknowledgment alone no longer ends the link: the service faults only when no heartbeat has been acknowledged for 0.6 s (the
  controller's own limit is 0.75 s); any other late acknowledgment still faults.
- Telemetry from the V0 bench firmware: 50 lines a second while the motor is on (Find zero or a set), 20 otherwise; it also carries
  homeForceLb, homeNoTravel, motorTorqueNm, frictionLb, frictionShare, frictionPerLb, frictionMeasured, ropeEndM, ropeEndNear,
  rampLbPerSecond, softStartM and the let-go fields (letGo, letGoCount, letGoLevel, letGoWhy, letGoMps, letGoAtM, letGoLb).
- The ESP32-S3 standing in for the Teensy uses CAN TX GPIO2 and RX GPIO1 (not Teensy pins 22 and 23): see `../firmware/README.md`.
