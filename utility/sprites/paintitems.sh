#!/bin/sh
# paintitems.sh - paint every object in items.txt with Draw Things
#
# For each object: a seed (the item alone, enlarged, edges softened) in
# art/seeds/objects/single/, then a painting in art/painted/objects/raw/,
# named <object>-<seed>.png. Objects already painted with that seed are
# skipped, so it can be stopped and run again. Draw Things must be running
# with its HTTP API server on port 7860, Qwen Image Edit 2511 and the edit
# Lightning LoRA chosen. Then packitems turns the paintings into game frames.
#
# From the repo root:   sh utility/sprites/paintitems.sh [seed] [only-this-object]
set -e
seed=${1:-1987}
only=$2
tool=$(mktemp -d)/itemseed
gcc -O2 $(sdl2-config --cflags) utility/sprites/itemseed.c $(sdl2-config --libs) -lSDL2_image -o "$tool"
mkdir -p art/seeds/objects/single art/painted/objects/raw
grep -v '^#' utility/sprites/items.txt | while IFS='|' read -r name frame part what; do
    [ -n "$name" ] || continue
    [ -z "$only" ] || [ "$only" = "$name" ] || continue
    s=art/seeds/objects/single/$name.png
    out=art/painted/objects/raw/$name-$seed.png
    [ -f "$out" ] && continue
    if [ ! -f "$s" ]; then
        "$tool" assets/shape_3_Objects_16x16_x116.png 16 16 "$frame" "$part" 5 128 "$s.small.png"
        sips -z 512 512 "$s.small.png" --out "$s" > /dev/null
        rm "$s.small.png"
    fi
    p=$(mktemp)
    cat > "$p" <<PROMPT
Repaint this tiny pixel-art game item as a detailed painted illustration of $what, in a rich hand-painted fantasy storybook style: soft painted shading, highlights and texture, smooth clean outlines, no pixel edges. Keep the same overall shape, colours, proportions and viewing angle as the pixel art. Draw it large, filling the middle of the picture. No shadow. Pure plain white background, nothing else in the picture, no text.
PROMPT
    python3 -I utility/sprites/drawthings.py "$s" "$out" "$p" "$seed" < /dev/null
    rm "$p"
done
