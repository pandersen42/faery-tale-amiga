#!/bin/sh
# paintfigures.sh - paint the standing characters in figures.txt with Draw Things
#
# For each: a seed (the frame alone, enlarged, edges softened) in
# art/seeds/figures/, then a painting in art/painted/figures/raw/, named
# <name>-<seed>.png. Ones already painted with that seed are skipped, so it
# can be stopped and run again. Lines whose name ends in = share another's
# painting and are not painted. Draw Things must be running with its HTTP API
# server on port 7860, Qwen Image Edit 2511 and the edit Lightning LoRA
# chosen. Then packfigures.sh turns the paintings into game frames.
#
# From the repo root:   sh utility/sprites/paintfigures.sh [seed] [only-this-one]
set -e
seed=${1:-1987}
only=$2
tool=$(mktemp -d)/itemseed
gcc -O2 $(sdl2-config --cflags) utility/sprites/itemseed.c $(sdl2-config --libs) -lSDL2_image -o "$tool"
mkdir -p art/seeds/figures art/painted/figures/raw
grep -v '^#' utility/sprites/figures.txt | while IFS='|' read -r name sheet frame what; do
    [ -n "$name" ] || continue
    case "$name" in *=) continue ;; esac
    [ -z "$only" ] || [ "$only" = "$name" ] || continue
    s=art/seeds/figures/$name.png
    out=art/painted/figures/raw/$name-$seed.png
    [ -f "$out" ] && continue
    if [ ! -f "$s" ]; then
        "$tool" assets/shape_${sheet}_*_16x32_x8.png 16 32 "$frame" full 4 128 "$s.small.png"
        sips -z 512 512 "$s.small.png" --out "$s" > /dev/null
        rm "$s.small.png"
    fi
    p=$(mktemp)
    cat > "$p" <<PROMPT
Repaint this tiny pixel-art game character as a detailed painted illustration of $what, in a rich hand-painted fantasy storybook style: soft painted shading, highlights and texture, smooth clean outlines, no pixel edges. Keep the same pose, outline, colours, proportions and viewing angle as the pixel art, the whole figure from head to feet. Draw it large, filling the middle of the picture from top to bottom. No shadow, no ground. Pure plain white background, nothing else in the picture, no text.
PROMPT
    python3 -I utility/sprites/drawthings.py "$s" "$out" "$p" "$seed" < /dev/null
    rm "$p"
done
