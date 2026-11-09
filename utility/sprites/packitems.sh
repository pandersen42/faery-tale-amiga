#!/bin/sh
# packitems.sh - turn the objects painted by paintitems.sh into the game's painted frames
#
# Uses art/painted/objects/raw/<object>-1987.png for each object in items.txt,
# unless art/painted/objects/chosen.txt names another seed ("herb 2024") or
# none ("herb -", to keep the original). Writes the strips hires.c loads into
# assets/hires/ and a preview of each beside its original into
# art/painted/objects/preview-<frames>.png.
#
# From the repo root:   sh utility/sprites/packitems.sh
set -e
tool=$(mktemp -d)/packitems
gcc -O2 $(sdl2-config --cflags) utility/sprites/packitems.c $(sdl2-config --libs) -lSDL2_image -lm -o "$tool"
chosen=art/painted/objects/chosen.txt
list=$(mktemp)
grep -v '^#' utility/sprites/items.txt | while IFS='|' read -r name frame part what; do
    [ -n "$name" ] || continue
    seed=$( [ -f $chosen ] && awk -v n="$name" '$1 == n { print $2 }' $chosen )
    seed=${seed:-1987}
    [ "$seed" = "-" ] && continue
    f=art/painted/objects/raw/$name-$seed.png
    if [ -f "$f" ]; then echo "$name|$frame|$part|$f"; fi
done > "$list"
echo "$(wc -l < "$list" | tr -d ' ') painted objects"
# the sets in hires.c: first frame, count
for set in "8 22" "31 1" "99 1" "102 1" "114 1"; do
    set -- $set
    last=$(( $1 + $2 - 1 ))
    name=$1; [ "$2" -gt 1 ] && name=$1-$last
    "$tool" assets/shape_3_Objects_16x16_x116.png $1 $2 8 assets/hires/shape_3_Objects_frames_$name.png \
        art/painted/objects/preview-$name.png < "$list" | tail -1
done
rm "$list"
