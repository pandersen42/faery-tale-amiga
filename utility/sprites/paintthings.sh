#!/bin/sh
# paintthings.sh - paint the whole things made of tiles in things.txt with Draw Things
#
# Way B in DRAWTHINGS-GRAPHICS.md. For each thing: a seed of an area of the map where it stands,
# its pixels that aren't ground on white (maptiles.swift thingseed, art/seeds/map/things/<name>.png);
# a painting (art/painted/map/things/raw/<name>-<seed>.png); and the painting cut back into its
# tiles (maptiles.swift thingpack, art/painted/map/tiles/<set>-<tile>.png), copied to
# assets/hires/map/tiles/, where ./fta -paintedmap draws them as it does the small things of way C.
# A tile used more than once in the thing is cut where it is first used. Things already painted
# with that seed are only cut again, so it can be stopped and run again. Draw Things must be
# running with its HTTP API server on port 7860.
#
# Each line of things.txt: name|region|tx|ty|tw|th|what|seed|tiles, where tiles (set-tile, space
# separated) are left out with -set-tile: ones better as a texture (way A), like a roof's slabs.
#
# From the repo root:   sh utility/sprites/paintthings.sh [seed|-] [name...]
set -e
given=${1:--}
[ $# -gt 0 ] && shift
dir=$(mktemp -d)
swiftc -O utility/sprites/maptiles.swift -o "$dir/maptiles"
mkdir -p art/seeds/map/things art/painted/map/things/raw art/painted/map/tiles assets/hires/map/tiles
grep -v '^#' utility/sprites/things.txt | while IFS='|' read -r name region tx ty tw th what chosen tiles; do
    [ -n "$name" ] || continue
    seed=$given
    [ "$seed" = - ] && seed=${chosen:-1987}
    if [ $# -gt 0 ]; then
        want=0
        for only in "$@"; do [ "$only" = "$name" ] && want=1; done
        [ $want = 1 ] || continue
    fi
    s=art/seeds/map/things/$name.png
    out=art/painted/map/things/raw/$name-$seed.png
    [ -f "$s" ] || "$dir/maptiles" thingseed "$region" "$tx" "$ty" "$tw" "$th" "$s"
    if [ ! -f "$out" ]; then
        p=$(mktemp)
        cat > "$p" <<PROMPT
Repaint this pixel-art game picture as a detailed painted illustration of $what, seen from above at the same slight angle as the pixel art, in a rich hand-painted fantasy storybook style: soft painted shading, highlights and texture, no pixel edges, no hard outlines. Keep exactly the same shapes, sizes, positions and colours as the pixel art, every edge where it is; do not move or resize anything. Paint only what is there: no grass, ground or shadows round it. Pure plain white background everywhere else, nothing else in the picture, no text.
PROMPT
        python3 -I utility/sprites/drawthings.py "$s" "$out" "$p" "$seed" 1024 < /dev/null
        rm "$p"
    fi
    # shellcheck disable=SC2086
    "$dir/maptiles" thingpack "$region" "$tx" "$ty" "$tw" "$th" "$out" art/painted/map/tiles $tiles |
        while read -r what f _; do
            if [ "$what" = wrote ]; then cp "$f" assets/hires/map/tiles/ && echo "$f"; fi
        done
done
rm -r "$dir"
