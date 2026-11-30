#!/bin/bash
# Opens the trainer app on the Pi's own screen and keeps it open (labwc, Waveshare 720x720). Called from ~/.config/labwc/autostart.
# Nov 26, 2026 (the app was missing from the screen after restarts): waits for the app as long as it takes, waits for an old browser to close
# before opening a new one (a new one sent its page to the closing one and quit), reopens the browser whenever it closes, one copy only.
# To reload the screen: pkill -x chromium   (it comes back by itself in a few seconds). Never reload it during Find zero or a set:
# the page holds the control lease, and closing it stops the trainer with a fault.
export XDG_RUNTIME_DIR=${XDG_RUNTIME_DIR:-/run/user/1000} WAYLAND_DISPLAY=${WAYLAND_DISPLAY:-wayland-0}
exec 9>/tmp/kiosk.lock
flock -n 9 || exit 0
while true; do
  until curl -s -o /dev/null -m 2 http://127.0.0.1:8767/touchscreen.html; do sleep 1; done
  for i in $(seq 1 20); do pgrep -x chromium > /dev/null || break; sleep 0.5; done
  pkill -9 -x chromium 2> /dev/null && sleep 1
  chromium --ozone-platform=wayland --password-store=basic --force-device-scale-factor=1.5 --kiosk --no-first-run --disable-session-crashed-bubble http://127.0.0.1:8767/touchscreen.html > /tmp/kiosk.log 2>&1
  sleep 2
done
