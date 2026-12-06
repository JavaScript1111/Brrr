#!/bin/sh
set -eu
target=$1
# Keep the installed browser and its fonts for future use, but do not
# start the graphical interface. The normal tty1 login remains available.
mkdir -p "$target/usr/share/fonts/truetype"
ln -sfn ../dejavu "$target/usr/share/fonts/truetype/dejavu"
