# V0 Pi app (as it ran on V0)

> **Not commissioned for general use. Never load-tested. No hardware stop switch was fitted on V0.**
>
> This is the app V0's Raspberry Pi ran in its last bench tests (November 24 to 27, 2026), at 20 lb and less with the rope pulled
> by hand. The Stop button on the screen is software, not an emergency stop. Building V0 is not recommended: see
> [../README.md](../README.md) and [../KNOWN_ISSUES.md](../KNOWN_ISSUES.md).

## What it does

- **A server on the Pi** (`server/`, Python standard library) on port **8767**. It holds the settings, the sets and their history
  (SQLite), decides which screen controls a set, and talks to the controller board over USB serial.
- **The trainer's screen** (`web/touchscreen.html`), shown full screen in Chromium (a kiosk) on the 4 in HDMI touch screen
  (Waveshare 4 in HDMI LCD (C), a 720 x 720 panel; the page is drawn at 480 x 480 and scaled 1.5 times). It has the resistance
  dial, the five resistance curves (Standard, Eccentric, Chain, Band, Reverse Chain), Start and Stop, Find zero, the rep count, a
  graph of the rope's travel, and the set history. During a set the big number is the pull right now (worked out from the motor's
  torque, not measured) and the dial shows the set resistance.
- **Other pages** served by the same server: `index.html` (the earlier companion screen), `training.html` (a training studio with
  more modes; on V0's controller those advanced modes are disabled), and `setup.html` (cable setup and a scale-calibration record).
- **Two modes.** *Simulation* (the default): a labelled pretend trainer inside the server, with no hardware; good for trying the
  screens on any computer. *Serial*: the server talks to the controller, on V0 an ESP32-S3 running [../firmware/](../firmware/),
  which drives the ODrive over CAN.

The controller decides what is safe. The app cannot raise its limits: it sends settings and commands and shows what the
controller reports. The app's own test limit is **20 lb**, on by default; it can be switched off on the screen (with a
confirmation), but the app still never asks for more than the controller allows (20 lb in the V0 bench firmware).

### What happens in use

1. The screen opens disarmed. Nothing moves when a page opens or reloads.
2. **Find zero** (Training dialog): the motor reels the rope in slowly until the knot and carabiner stop at the exit; that sets
   the zero. Start stays disabled until there is a zero, and every restart or fault needs a new one. A *Find zero pull
   (developer)* row (1 to 20 lb) appears in serial mode, because V0's drivetrain needed more than the default 7 lb to move.
3. **Start set**, pull, **Stop** or **Finish set**. Resistance and curve can be changed during a set from the screen that started
   it.
4. The screen that starts a set must keep it: it renews its claim every 0.4 s and loses it after 1.5 s; if the page is hidden or
   closed, the set stops. Never reload the kiosk during Find zero or a set.
5. If the controller faults, the screen shows `Stopped: <fault>` in plain words where it can. Clear it, then Find zero again.

## Install on a Raspberry Pi

V0 used a Raspberry Pi 4 with Raspberry Pi OS (64-bit, desktop, with the labwc Wayland desktop and Chromium). Python 3.11 or later.

1. **Get the folder onto the Pi**, for example `git clone` this repository on the Pi, or copy `v0/pi-app` across. Then:

   ```sh
   sudo apt install python3-venv curl   # Chromium comes with the desktop image; kiosk_app.sh starts it as `chromium`
   cd pi-app                            # wherever you put it
   less deploy/install.sh        # read it first
   sudo sh deploy/install.sh
   ```

   `install.sh` makes a system user `kinetiq` (added to the `dialout` group for the serial port), copies `server/`, `web/` and
   `deploy/` to `/opt/kinetiqgym/software`, makes a Python environment in `/opt/kinetiqgym/venv` and installs
   `server/requirements.txt` into it (pyserial for the serial link, qrcode for plan QR codes; pip downloads them), writes
   `/etc/kinetiqgym.env` (mode 600) from `deploy/kinetiqgym.env.example` if it is not there yet, and installs the systemd service
   `kinetiqgym`. It does not start anything.

2. **Try it in simulation:**

   ```sh
   sudo systemctl enable --now kinetiqgym
   curl -s http://127.0.0.1:8767/api/state      # answers with "transport":"simulation"
   ```

   The data lives in `/var/lib/kinetiqgym/training.sqlite3`. Logs: `journalctl -u kinetiqgym`.

3. **Connect the controller.** Flash the firmware first ([../firmware/README.md](../firmware/README.md)), then plug the ESP32-S3's
   USB-C port marked **USB** into the Pi (not the one marked UART or COM). Find its name:

   ```sh
   ls -l /dev/serial/by-id/
   # usb-Espressif_USB_JTAG_serial_debug_unit_<the board's MAC address>-if00 -> ../../ttyACM0
   ls -l /dev/ttyACM0
   ```

   If the device's group is not `dialout` (on V0 it came up as `plugdev`, which the service user cannot open), install the udev rule
   that puts Espressif's USB serial (303a:1001) in `dialout`, then unplug and replug the board:

   ```sh
   sudo cp deploy/99-kinetiq-esp32.rules /etc/udev/rules.d/
   sudo udevadm control --reload-rules
   ```

4. **Switch the app to the controller.** Edit `/etc/kinetiqgym.env` (`sudo nano /etc/kinetiqgym.env`):

   ```sh
   KINETIQ_HOST=127.0.0.1
   KINETIQ_TRANSPORT=serial
   KINETIQ_SERIAL_PORT=/dev/serial/by-id/usb-Espressif_USB_JTAG_serial_debug_unit_<...>-if00
   ```

   Use the by-id path, not `ttyACM0`, which can change. Then `sudo systemctl restart kinetiqgym`. `/api/state` should now say
   `"transport":"serial"` and `"connected":true`. Restarting the service never arms the motor. To go back to simulation, set
   `KINETIQ_TRANSPORT=simulation` and restart.

5. **Start the screen at login.** On Raspberry Pi OS with labwc, add this line to `~/.config/labwc/autostart` (make the file if
   needed) and log in again:

   ```sh
   bash /opt/kinetiqgym/software/deploy/kiosk_app.sh &
   ```

   `kiosk_app.sh` waits for the app, opens `touchscreen.html` in Chromium in kiosk mode (Wayland, scale 1.5 for the 720 x 720
   panel), reopens it if it closes, and runs one copy only. To reload the screen: `pkill -x chromium`. On an X11 desktop, remove
   `--ozone-platform=wayland` from the script (not tried on V0).

6. **The touch screen.** Connect it to the Pi by HDMI and by its USB-C (touch and power). Set the touch selector switch on the
   screen's back to **USB**, not I2C, then unplug and replug its USB-C: it reads the switch only at power-up. On I2C the touch
   reports a zero-size area and does nothing.

## Secrets and other devices

The app needs no secret or account in the way V0 ran it: listening on `127.0.0.1` only, the server makes a new random key each
time it starts and gives it only to pages opened on the Pi itself (`/api/bootstrap`). To use the screens from a computer, forward
the port over ssh (`ssh -L 8767:127.0.0.1:8767 <user>@<pi>`, then open `http://127.0.0.1:8767/touchscreen.html`).

To let phones or other computers on your network connect directly, set your own key in `/etc/kinetiqgym.env`:

```sh
KINETIQ_HOST=0.0.0.0
KINETIQ_PAIRING_TOKEN=<at least 24 random characters>
```

Make one on the Pi with `python3 -c "import secrets; print(secrets.token_urlsafe(32))"`, keep the file mode 600, never publish
it, and restart the service. Every device, the Pi's own screen included, then has to enter that key ("Pairing key" in the
connection dialog). The server speaks plain HTTP: use it only on a network you trust, never on the internet.

## Run and test on a computer

From this folder, with Python 3.11 or later (no extra packages needed for simulation):

```sh
python -m server --port 8767 --data data/training.sqlite3
# open http://127.0.0.1:8767/touchscreen.html
python -m unittest discover -s server/tests -v
node --test web/model.test.js web/client.test.js web/dom.test.js
```

## Files

| Path | What |
|---|---|
| `server/` | The server: `__main__.py` (start), `http.py` (pages and API), `service.py` (sets, control, limits), `serial_link.py` (the USB link to the controller), `model.py` (profiles and the simulation), `training_v2.py`, `profiles_v2.py`, `store*.py` (SQLite), `calibration.py`, `sharing.py`; `tests/` |
| `web/` | The pages. `touchscreen.*` is the trainer's screen; `client.js` and `model.js` are shared; `fonts/` holds Barlow Semi Condensed (SIL Open Font License, `fonts/OFL.txt`) |
| `deploy/` | `install.sh`, `kinetiqgym.service`, `kinetiqgym.env.example`, `kiosk_app.sh` (the kiosk script V0's Pi ran), `99-kinetiq-esp32.rules` (the udev rule) |
| `docs/` | `CONTRACT.md` (the HTTP API and the serial protocol), `INITIAL_SETUP.md` (Find zero and scale calibration, written for the locked default build: read its first note) |

The names `kinetiqgym`, `kinetiq` and `KINETIQ_*` in the code, the service and the settings are the project's earlier name; they
are kept so the files match what ran on V0.

Licence: GPL-3.0, see [LICENSE.md](LICENSE.md).
