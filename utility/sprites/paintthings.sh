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
# A thing in the colours of the ground round it, or against a wall, can have its outline drawn by
# hand as art/seeds/map/things/<name>-mask.png (tw x th tiles of game pixels, dark where it is the
# thing): it is used instead of the ground kinds for both the seed and the cut.
#
# From the repo root:   sh utility/sprites/paintthings.sh [seed|-] [name...]
set -e
given=${1:--}
[ $# -gt 0 ] && shift
dir=$(mktemp -d)
swiftc -O utility/sprites/maptiles.swift -o "$dir/maptiles"
mkdir -p art/seeds/map/things art/painted/map/things/raw art/painted/map/tiles assets/hires/map/tiles
grow=${THINGGROW:-}
grep -v '^#' utility/sprites/things.txt | while IFS='|' read -r name region tx ty tw th what chosen tiles; do
    [ -n "$name" ] || continue
    seed=$given
    [ "$seed" = - ] && seed=${chosen:-1987}
    if [ $# -gt 0 ]; then
        want=0
        for only in "$@"; do [ "$only" = "$name" ] && want=1; done
        [ $want = 1 ] || continue
    fi
    # a thing's outline drawn by hand, if it has one (maptiles.swift THINGMASK): painted alone on
    # white, Draw Things moves and shrinks it, so its painting is fitted onto the outline
    # (THINGFIT) and cut a little wider than it (THINGGROW, 2 unless given)
    if [ -f "art/seeds/map/things/$name-mask.png" ]; then
        THINGMASK=art/seeds/map/things/$name-mask.png THINGFIT=1 THINGGROW=${grow:-2}
        export THINGMASK THINGFIT THINGGROW
    else
        unset THINGMASK THINGFIT THINGGROW
        if [ -n "$grow" ]; then THINGGROW=$grow; export THINGGROW; fi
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
