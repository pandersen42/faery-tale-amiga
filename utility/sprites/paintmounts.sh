#!/bin/sh
# paintmounts.sh - paint the raft and the swan (shape_4_Raft, two still frames)
# with Draw Things, then pack them into the game's painted frames
#
# Like paintfigures.sh and packfigures.sh: a seed of each frame alone in
# art/seeds/mounts/single/, a painting in art/painted/mounts/raw/<name>-<seed>.png
# (skipped if there), then the strip hires.c loads in assets/hires/ and a
# preview in art/painted/mounts/preview-4.png. Draw Things must be running with
# its HTTP API server on port 7860, Qwen Image Edit 2511 and the edit Lightning
# LoRA chosen.
#
# From the repo root:   sh utility/sprites/paintmounts.sh [seed]
set -e
seed=${1:-1987}
dir=$(mktemp -d)
gcc -O2 $(sdl2-config --cflags) utility/sprites/itemseed.c $(sdl2-config --libs) -lSDL2_image -o "$dir/itemseed"
gcc -O2 $(sdl2-config --cflags) utility/sprites/packitems.c $(sdl2-config --libs) -lSDL2_image -lm -o "$dir/packitems"
sheet=assets/shape_4_Raft_32x32_x2.png
mkdir -p art/seeds/mounts/single art/painted/mounts/raw
list=$dir/list
: > "$list"
while IFS='|' read -r name frame what; do
    s=art/seeds/mounts/single/$name.png
    out=art/painted/mounts/raw/$name-$seed.png
    if [ ! -f "$s" ]; then
        "$dir/itemseed" $sheet 32 32 "$frame" full 4 128 "$s.small.png"
        sips -z 512 512 "$s.small.png" --out "$s" > /dev/null
        rm "$s.small.png"
    fi
    if [ ! -f "$out" ]; then
        cat > "$dir/prompt" <<PROMPT
Repaint this tiny pixel-art game item as a detailed painted illustration of $what, in a rich hand-painted fantasy storybook style: soft painted shading, highlights and texture, smooth clean outlines, no pixel edges. Keep the same shape, outline, colours, proportions and viewing angle as the pixel art. Draw it large, filling the middle of the picture. Pure plain white background, nothing else in the picture, no text.
PROMPT
        ${PAINT:-python3 -I utility/sprites/drawthings.py} "$s" "$out" "$dir/prompt" "$seed" < /dev/null
    fi
    echo "$name|$frame|full|$out" >> "$list"
done <<'LIST'
raft|0|a square raft of rough wooden logs seen straight from above, the logs lying side by side running left to right, stacked from top to bottom, lashed with rope, filling a square, with a few small white splashes of water along its bottom edge
swan|1|a large golden swan seen from the side, its neck curved gracefully, its feathers glowing orange, gold and yellow, its wings folded, with a small dark shadow beneath it
LIST
"$dir/packitems" $sheet 0 2 8 assets/hires/shape_4_Raft_frames_0-1.png art/painted/mounts/preview-4.png 32 < "$list" | tail -1
