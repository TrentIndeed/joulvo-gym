# Application screens

`index.html` implements the phone screens from the project's earlier film mock-up.
`touchscreen.html` retains the original film touchscreen's markup and styling,
with service telemetry and controls replacing the animation adapter.

The app uses the Pi service API. Opening or reloading either screen never starts
a set. Page hiding or navigation requests Stop; server and MCU watchdogs handle
lost connections. The current set can subsequently be resumed or finished.

Pairing credentials and the control client ID live in `sessionStorage`, so the
same tab retains its unfinished-set identity across reloads and navigation
between the companion and touchscreen. A fresh independent tab receives a new
identity. Browser **Duplicate tab** can clone sessionStorage, including that ID;
open a fresh tab instead when a separate controller identity is wanted. This ID
is an ownership label, not a security credential; authentication uses the pairing
token. Restoring an ID never restores active heartbeat ownership automatically.

Run checks from `pi-app/`:

```powershell
node --test web/model.test.js web/client.test.js web/dom.test.js
```
