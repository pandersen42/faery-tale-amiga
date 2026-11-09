#!/bin/sh
# paintbar.sh - paint the status bar's parchment scroll and compass with Draw Things
#
# From art/seeds/bar/scroll.png and compass.png (barseed.sh, then
# "swift utility/sprites/statusbar.swift seeds"), paintings in art/painted/bar/<name>-<seed>.png. Draw Things must
# be running with its HTTP API on port 7860, Qwen Image Edit 2511 and the
# edit Lightning LoRA. Then "swift utility/sprites/statusbar.swift" packs them.
#
# From the repo root:   sh utility/sprites/paintbar.sh [seed] [only-this-one]
set -e
seed=${1:-1987}
only=$2
mkdir -p art/painted/bar
style="in a rich hand-painted fantasy storybook style: soft painted shading, light and texture, smooth clean edges, no pixel edges"
paint() {  # name size what
    [ -z "$only" ] || [ "$only" = "$1" ] || return 0
    out=art/painted/bar/$1-$seed.png
    [ -f "$out" ] && return 0
    p=$(mktemp)
    echo "$3" > "$p"
    python3 -I utility/sprites/drawthings.py art/seeds/bar/$1.png "$out" "$p" "$seed" "$2" < /dev/null
    rm "$p"
}
paint scroll 1024x256 "Repaint this pixel-art picture as a detailed painting $style: a wide sheet of old peach-coloured parchment with torn, slightly burnt brown edges, lying flat on a pure black background. Keep exactly the same shape, size, position and colours as the pixel art, filling the picture the same way. The parchment is blank: no writing, no text, no marks."
paint compass 512x576 "Repaint this pixel-art picture as a detailed painting $style: a square slab of grey carved stone with rough chipped edges on a pure black background, carved with a compass rose: a black ring with crossed lines, four red-and-orange diamond pointers to north, south, east and west and four small red diagonal pointers, and the letters N, S, E and W carved around it. Keep exactly the same shapes, layout, size, position and colours as the pixel art."
