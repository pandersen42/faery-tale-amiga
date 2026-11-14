#!/bin/sh
# packfigures.sh - turn the standing characters painted by paintfigures.sh into
# the game's painted frames
#
# Uses art/painted/figures/raw/<name>-1987.png for each in figures.txt, unless
# art/painted/figures/chosen.txt names another seed ("wizard 2024") or none
# ("wizard -", to keep the original, or "king none", to leave the frames
# empty when the figure is painted into the map's tiles); a name ending in = uses the painting of
# the name before it. Writes the strips hires.c loads, one per sheet, into
# assets/hires/, and a preview of each beside its original into
# art/painted/figures/preview-<sheet>.png.
#
# From the repo root:   sh utility/sprites/packfigures.sh
set -e
tool=$(mktemp -d)/packitems
gcc -O2 $(sdl2-config --cflags) utility/sprites/packitems.c $(sdl2-config --libs) -lSDL2_image -lm -o "$tool"
chosen=art/painted/figures/chosen.txt
for sheet in 13 14 15 16 17; do
    list=$(mktemp)
    grep -v '^#' utility/sprites/figures.txt | while IFS='|' read -r name s frame what; do
        [ "$s" = "$sheet" ] || continue
        base=${name%=}
        seed=$(awk -v n="$base" '$1 == n { print $2 }' $chosen 2>/dev/null || true)
        seed=${seed:-1987}
        [ "$seed" = "-" ] && continue
        if [ "$seed" = "none" ]; then echo "$name|$frame|none|-"; continue; fi
        f=art/painted/figures/raw/$base-$seed.png
        if [ -f "$f" ]; then echo "$name|$frame|full|$f"; fi
    done > "$list"
    file=$(ls assets/shape_${sheet}_*_16x32_x8.png)
    out=assets/hires/$(basename "$file" .png | sed 's/_16x32_x8//')_frames_0-7.png
    "$tool" "$file" 0 8 8 "$out" art/painted/figures/preview-$sheet.png 32 < "$list" | tail -1
    rm "$list"
done
