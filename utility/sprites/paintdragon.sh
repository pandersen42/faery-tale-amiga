#!/bin/sh
# paintdragon.sh - paint the dragon (shape_10_Dragon, five frames of 48 x 40)
# with Draw Things, then pack it into the game's painted frames
#
# The dragon stays on its rock: frames 0 to 2 differ only by its head moving
# a pixel or two, so they share frame 0's painting (two paintings would make
# it jump); 3 and 4, falling and dead, are painted on their own. As
# paintmounts.sh: seeds in art/seeds/enemies/single/, paintings in
# art/painted/enemies/raw/<name>-<seed>.png (skipped if there), the strip in
# assets/hires/ and a preview in art/painted/enemies/preview-10.png.
#
# From the repo root:   sh utility/sprites/paintdragon.sh [seed]
set -e
seed=${1:-1987}
dir=$(mktemp -d)
gcc -O2 $(sdl2-config --cflags) utility/sprites/itemseed.c $(sdl2-config --libs) -lSDL2_image -o "$dir/itemseed"
gcc -O2 $(sdl2-config --cflags) utility/sprites/packitems.c $(sdl2-config --libs) -lSDL2_image -lm -o "$dir/packitems"
sheet=assets/shape_10_Dragon_48x40_x5.png
mkdir -p art/seeds/enemies/single art/painted/enemies/raw
list=$dir/list
: > "$list"
while IFS='|' read -r name frame what; do
    base=${name%=}
    out=art/painted/enemies/raw/$base-$seed.png
    case "$name" in
    *=) echo "$name|$frame|full|$out" >> "$list"; continue ;;
    esac
    s=art/seeds/enemies/single/$name.png
    if [ ! -f "$s" ]; then
        "$dir/itemseed" $sheet 48 40 "$frame" full 5 256 "$s.small.png"
        sips -z 512 512 "$s.small.png" --out "$s" > /dev/null
        rm "$s.small.png"
    fi
    if [ ! -f "$out" ]; then
        cat > "$dir/prompt" <<PROMPT
Repaint this small pixel-art game creature as a detailed painted illustration of $what, in a rich hand-painted fantasy storybook style: soft painted shading, highlights and texture, smooth clean outlines, no pixel edges. Keep the same pose, outline, colours, proportions and viewing angle as the pixel art. Draw it large, filling the middle of the picture. Pure plain white background, nothing else in the picture, no text.
PROMPT
        ${PAINT:-python3 -I utility/sprites/drawthings.py} "$s" "$out" "$dir/prompt" "$seed" < /dev/null
    fi
    echo "$name|$frame|full|$out" >> "$list"
done <<'LIST'
dragon|0|a great orange and gold dragon with huge spread bat-like wings, its long neck curled up in an S, a small head with a yellow eye and a green forked tongue, its long tail curling down, perched on a dark grey rock
dragon=|1|
dragon=|2|
dragon-falling|3|a great orange and gold dragon collapsing onto a dark grey rock, its wings crumpled and its neck drooping, with grey wisps of smoke around it
dragon-dead|4|a dead orange and gold dragon fallen in a heap on a dark grey rock, wings and neck sprawled, with grey wisps of smoke around it
LIST
"$dir/packitems" $sheet 0 5 8 assets/hires/shape_10_Dragon_frames_0-4.png art/painted/enemies/preview-10.png 40 < "$list" | tail -1
