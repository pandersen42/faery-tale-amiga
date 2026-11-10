#!/bin/sh
# painttiles.sh - paint the small things on plain ground in tilethings.txt with Draw Things
#
# Way C in DRAWTHINGS-GRAPHICS.md. For each tile: a seed of the tile's pixels that aren't
# ground, on white (maptiles.swift tileseed, art/seeds/map/tiles/<set>-<tile>.png); a painting
# (art/painted/map/tiles/raw/<set>-<tile>-<seed>.png); and the painting cut back to a 64 x 128
# tile with see-through ground (maptiles.swift tilepack), copied to assets/hires/map/tiles/,
# where ./fta -paintedmap draws it over the painted ground. Tiles already painted with that
# seed are only packed again, so it can be stopped and run again. Draw Things must be running
# with its HTTP API server on port 7860.
#
# Each line of tilethings.txt may end with |<seed>, the seed whose painting is in use; without a
# seed on the command line, each tile is painted (or packed) with that one.
#
# From the repo root:   sh utility/sprites/painttiles.sh [seed|-] [set-tile...]
set -e
given=${1:--}
[ $# -gt 0 ] && shift
dir=$(mktemp -d)
swiftc -O utility/sprites/maptiles.swift -o "$dir/maptiles"
mkdir -p art/seeds/map/tiles art/painted/map/tiles/raw assets/hires/map/tiles
grep -v '^#' utility/sprites/tilethings.txt | while IFS='|' read -r set tile what chosen; do
    [ -n "$set" ] || continue
    seed=$given
    [ "$seed" = - ] && seed=${chosen:-1987}
    if [ $# -gt 0 ]; then
        want=0
        for only in "$@"; do [ "$only" = "$set-$tile" ] && want=1; done
        [ $want = 1 ] || continue
    fi
    s=art/seeds/map/tiles/$set-$tile.png
    out=art/painted/map/tiles/raw/$set-$tile-$seed.png
    [ -f "$s" ] || "$dir/maptiles" tileseed "$set" "$tile" "$s"
    if [ ! -f "$out" ]; then
        p=$(mktemp)
        cat > "$p" <<PROMPT
Repaint this tiny pixel-art game tile as a detailed painted illustration of $what, seen from above at the same slight angle as the pixel art, in a rich hand-painted fantasy storybook style: soft painted shading, highlights and texture, no pixel edges, no hard outlines. Keep exactly the same shape, size, position and colours as the pixel art; do not make it bigger or move it. Paint only the thing itself: no shadow, no grass, sand, snow or ground around it. Pure plain white background everywhere else, nothing else in the picture, no text.
PROMPT
        python3 -I utility/sprites/drawthings.py "$s" "$out" "$p" "$seed" 512 < /dev/null
        rm "$p"
    fi
    "$dir/maptiles" tilepack "$set" "$tile" "$out" art/painted/map/tiles/$set-$tile.png
    cp art/painted/map/tiles/$set-$tile.png assets/hires/map/tiles/
done
