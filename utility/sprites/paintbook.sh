#!/bin/sh
# paintbook.sh - paint the storybook of the game's opening with Draw Things
#
# From the seeds bookpages.swift makes in art/seeds/book/, paintings in
# art/painted/book/<name>-<seed>.png; ones already painted are skipped. Draw
# Things must be running with its HTTP API server on port 7860, Qwen Image
# Edit 2511 and the edit Lightning LoRA chosen. Then
# "swift utility/sprites/bookpages.swift pack" makes the game's pages.
#
# From the repo root:   sh utility/sprites/paintbook.sh [seed] [only-this-one]
set -e
seed=${1:-1987}
only=$2
[ -f art/seeds/book/book.png ] || swift utility/sprites/bookpages.swift seeds
mkdir -p art/painted/book
style="in a rich hand-painted fantasy storybook style: soft painted shading, light and texture, smooth clean edges, no pixel edges"
portrait="Keep the same composition, pose, face, hair, clothes and colours as the pixel art, filling the whole picture. No frame, no border, no text."
cap="Keep the same letter, shape, colours and pattern, filling the whole picture. Only this one letter, no other text."
paint() {  # name size what
    [ -z "$only" ] || [ "$only" = "$1" ] || return 0
    out=art/painted/book/$1-$seed.png
    [ -f "$out" ] && return 0
    p=$(mktemp)
    echo "$3" > "$p"
    python3 -I utility/sprites/drawthings.py art/seeds/book/$1.png "$out" "$p" "$seed" "$2" < /dev/null
    rm "$p"
}
paint book 1024x640 "Repaint this pixel-art picture of an open storybook as a detailed painting $style. The book lies open on a dark red cloth: thick old parchment pages with a gold-and-red framed picture of a walled village on the left page. Keep the book, its pages, the frame and the picture exactly the same size and in exactly the same place. The right-hand page stays blank, plain old parchment with no writing at all. No text anywhere."
paint village 512x704 "Repaint this pixel-art picture as a detailed painting $style: a small walled village of log houses with thatched roofs behind a grey stone wall, dark green hills and grey mountains behind, a ruined tower on a peak, a thin crescent moon in a pale lavender evening sky. Keep the same composition, viewpoint and colours as the pixel art, filling the whole picture. No frame, no border, no text."
paint julian 512x704 "Repaint this pixel-art portrait as a detailed painting $style: Julian, a brave young man with shoulder-length black hair and blue eyes, a faint confident smile, in a plain red tunic, against green hills and brown mountains under a pale blue sky. $portrait"
paint phillip 512x704 "Repaint this pixel-art portrait as a detailed painting $style: Phillip, a clever young man with tousled auburn hair, seen in profile facing right, in a blue tunic with grey leather gauntlets and a patterned silver belt, one hand resting on his hip, against a starry night sky with a crescent moon and dark green trees. $portrait"
paint kevin 512x704 "Repaint this pixel-art portrait as a detailed painting $style: Kevin, a gentle young man with long pale blond hair, sitting at ease in a mustard-yellow tunic over grey sleeves and leggings with a silver belt, in front of green leafy forest and brown tree trunks. $portrait"
paint cap-O 512x384 "Repaint this pixel-art illuminated capital letter O as a detailed medieval illuminated manuscript initial $style: a blue-grey letter O on a blue tiled square with a thin green border. $cap"
paint cap-T 512x384 "Repaint this pixel-art illuminated capital letter T as a detailed medieval illuminated manuscript initial $style: an orange-red letter T on green Celtic knotwork in a square with a red border. $cap"
paint cap-P 512x384 "Repaint this pixel-art illuminated capital letter P as a detailed medieval illuminated manuscript initial $style: a white letter P outlined in red on a dark red square patterned with orange-and-yellow roundels. $cap"
paint cap-G 512x512 "Repaint this pixel-art illuminated capital letter G as a detailed medieval illuminated manuscript initial $style: a white and brown letter G on a dark blue patterned square with a thin dark border. $cap"
