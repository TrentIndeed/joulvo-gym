# Pi application service

Run from `pi-app/` (the folder above this one) with Python 3.11 or later:

```sh
python -m server --port 8767 --data data/training.sqlite3
python -m unittest discover -s server/tests -v
```

The default transport is a labeled simulation. Starting the process or loading
the app never starts a set. Completed sets and the editable training plan persist
in SQLite; an interrupted, unfinished set is not recovered after a process crash.
No prefilled workout history is created. Service and simulator use only Python's
standard library.

For a commissioned Teensy (on V0: the ESP32-S3 standing in for it), install `server/requirements.txt`, then explicitly use:

```sh
python -m server --transport serial --serial-port /dev/serial/by-id/DEVICE --data data/training.sqlite3
```

`KINETIQ_SERIAL_PORT` can supply the serial-port argument. Device discovery,
automatic motor calibration, flashing, automatic reconnect, and automatic restart
of training are intentionally absent. Restart the service after repairing a failed
serial connection; clear the MCU fault explicitly. The Arduino's commissioning
and zero checks still apply: start is refused until Find zero (`home`) has set the
zero; there is no manual zero. Pi cannot raise firmware limits.

The service authenticates control commands, plans and history with a bearer token.
On a loopback-only listener, `/api/bootstrap` supplies a randomly generated token
to the local interface. A non-loopback `--host` requires an explicitly configured
`KINETIQ_PAIRING_TOKEN` (at least 24 characters). Bootstrap is disabled on that
listener, including for local clients; users enter the token in the app. Tokens
are never printed. The built-in HTTP server does not provide TLS: use a trusted
isolated LAN or a separately configured TLS reverse proxy, not direct internet
exposure. No Bluetooth transport is implemented by this service.

Only one client owns an active or unfinished set. Keepalive refresh is required
every 400 ms and expires at 1500 ms. A backgrounded browser may lose its lease;
it must not restart training automatically when foregrounded. Any authenticated
client can stop; only the set's owner can finish/reset/resume it. Profile changes
require finishing the previous set. `finish` persists one UUID once and resets
counters. Repetition-target completion stops while retaining the set for finish.

Serial frames are bounded NDJSON with correlated sequence/acknowledgment checks.
Teensy telemetry drives the real-device state; stale feedback, lost acknowledgments
or unexpected activation fault the service. Fresh telemetry after a state-change
acknowledgment is required before interpreting it as a contradictory device state.
The MCU and drive watchdogs remain independent of HTTP and Python scheduling.

Simulation uses the source film's Standard, Eccentric, Chain, Band and Reverse
Chain formulas and a deterministic 0.6 m demonstration stroke by default. Work is
the positive integral of simulated or torque-estimated force times payout speed;
it is not a load-cell measurement or metabolic energy. The simulator is not a
validated mechanical plant and does not certify motor force, timing or dynamics.
