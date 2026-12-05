#!/bin/sh
set -eu
# Keep /bin/sh (BusyBox) for startup scripts and DHCP; use brsh at login.
sed -i 's|^\(root:[^:]*:[^:]*:[^:]*:[^:]*:[^:]*:\).*|\1/bin/brsh|' "$1/etc/passwd"
printf '%s\n' /bin/brsh >> "$1/etc/shells"
