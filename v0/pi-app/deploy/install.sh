#!/bin/sh
# Run explicitly on the Pi, after inspecting this script. Never run on a motor host implicitly.
set -eu
if [ "$(id -u)" -ne 0 ]; then
  echo 'Run with sudo on the intended Raspberry Pi.' >&2
  exit 1
fi
source_dir=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
if [ ! -f "$source_dir/server/__main__.py" ]; then
  echo 'Cannot locate software/server/__main__.py' >&2
  exit 1
fi
if [ "$source_dir" = /opt/kinetiqgym/software ]; then
  echo 'Run installer from the source checkout, not its installed destination.' >&2
  exit 1
fi
command -v python3 >/dev/null
id kinetiq >/dev/null 2>&1 || useradd --system --user-group --home-dir /var/lib/kinetiqgym --shell /usr/sbin/nologin kinetiq
usermod -a -G dialout kinetiq
install -d -m 755 /opt/kinetiqgym/software
# Runtime files only; do not copy dev data, secrets, caches or vendor references.
for folder in server web deploy; do
  install -d -m 755 "/opt/kinetiqgym/software/$folder"
  cp -R "$source_dir/$folder/." "/opt/kinetiqgym/software/$folder/"
done
python3 -m venv /opt/kinetiqgym/venv
/opt/kinetiqgym/venv/bin/python -m pip install -r "$source_dir/server/requirements.txt"
install -d -o kinetiq -g kinetiq -m 700 /var/lib/kinetiqgym
if [ ! -f /etc/kinetiqgym.env ]; then
  install -m 600 "$source_dir/deploy/kinetiqgym.env.example" /etc/kinetiqgym.env
fi
install -m 644 "$source_dir/deploy/kinetiqgym.service" /etc/systemd/system/kinetiqgym.service
systemctl daemon-reload
echo 'Installed without starting or enabling the service.'
echo 'Review /etc/kinetiqgym.env, then: sudo systemctl enable --now kinetiqgym'
