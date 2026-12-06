#!/bin/sh
set -eu
target=$1
# Browser uses tty1; retain a recovery login and brsh on tty2.
sed -i -e '/# GENERIC_SERIAL$/d' \
    -e '\|^tty1::respawn:/usr/bin/start-browser$|d' \
    -e '\|^tty2::respawn:/sbin/getty -L tty2 0 vt100$|d' \
    "$target/etc/inittab"
printf '\n%s\n%s\n' \
    'tty1::respawn:/usr/bin/start-browser' \
    'tty2::respawn:/sbin/getty -L tty2 0 vt100' >> "$target/etc/inittab"
# NetSurf's framebuffer frontend searches this path for DejaVu fonts.
mkdir -p "$target/usr/share/fonts/truetype"
ln -sfn ../dejavu "$target/usr/share/fonts/truetype/dejavu"
