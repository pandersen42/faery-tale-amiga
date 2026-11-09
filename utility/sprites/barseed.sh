#!/bin/sh
# barseed.sh - the status bar, plain and with every compass pointer lit, in
# art/seeds/bar/ (see barseed.c); statusbar.swift seeds cuts them up.
# From the repo root.
set -e
d=$(mktemp -d)
sed -n '/^UBYTE nhinor/,/};/p;/^UBYTE nhivar/,/};/p' fsubs.c > $d/planes.h
gcc -I$d $(sdl2-config --cflags) utility/sprites/barseed.c $(sdl2-config --libs) -lSDL2_image -o $d/barseed
mkdir -p art/seeds/bar
$d/barseed assets/hiscreen.png art/seeds/bar/hiscreen-plain.png art/seeds/bar/hiscreen-lit.png
