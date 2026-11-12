#!/bin/sh
# paintmap.sh - paint the map's ground textures with Draw Things (way A in DRAWTHINGS-GRAPHICS.md)
#
# For each kind of ground in mapkinds.txt: a seed of that ground from the region
# (art/seeds/map/<kind>.png), a painting (art/painted/map/raw/<kind>-<seed>.png, skipped if
# there), and the painting made to join itself at its edges (art/painted/map/<kind>.png), which
# maptiles.swift preview uses; then copies them and the kinds list into assets/hires/map/ for the
# game's painted ground (paintmap.c).
#
# With "plain", Draw Things invents the ground instead, from a seed of one flat colour
# (art/seeds/map/plain/<kind>.png): paintings in raw/<kind>-plain-<seed>.png and textures in
# art/painted/map/plain/, to compare with the others (maptiles.swift preview, MAPTEX=...). Copy the
# better one to art/painted/map/<kind>.png. With "soft" the same, asking for soft brush dabs with no
# lines or squiggles (raw/<kind>-soft-<seed>.png, art/painted/map/soft/). With "felt", wool felt
# in the seed's colour, a fine even grain rather than a picture of the ground (raw/<kind>-felt-
# <seed>.png, art/painted/map/felt/): the grass in use, made a muted green with its grain stronger. Kinds named after it are the only ones painted.
#
# Long grass is painted as blades (longgrass-blades.png) whose dark gaps would show black; its
# texture is the blades laid over the grass texture (maptiles.swift underlay), made again here
# every time, so it follows whichever grass is in art/painted/map/.
#
# The seed comes from the region given, so paint each kind with a region it's in: snow 0,
# swamp 2, desert 4, stones and lava 6, planks and the other indoor floors 8, cavefloor 9, the rest 5.
#
# From the repo root:   sh utility/sprites/paintmap.sh [region] [seed] [mode] [kind...]
set -e
region=${1:-5}
seed=${2:-1987}
mode=${3:-copy}
[ $# -gt 3 ] && shift 3 && only=" $* "
dir=$(mktemp -d)
swiftc -O utility/sprites/maptiles.swift -o "$dir/maptiles"
mkdir -p art/seeds/map art/painted/map/raw
while IFS='|' read -r kind what; do
    case "${only:- $kind }" in *" $kind "*) ;; *) continue ;; esac
    if [ "$mode" = felt ]; then
        s=art/seeds/map/plain/$kind.png
        out=art/painted/map/raw/$kind-felt-$seed.png
        tex=art/painted/map/felt/$kind.png
        mkdir -p art/painted/map/felt
        cat > "$dir/prompt" <<PROMPT
Make this a seamless close-up photo texture of plain wool felt fabric, seen straight down from directly above, filling the whole picture evenly from edge to edge, in the main colour of this picture. Soft matte surface of fine matted fibres with a very fine, even fuzzy grain and only the gentlest variation in shade. Flat even lighting. No pattern, no lines, no seams, no stitches, no folds, no wrinkles, no edges, no objects, no text.
PROMPT
    elif [ "$mode" = soft ]; then
        s=art/seeds/map/plain/$kind.png
        out=art/painted/map/raw/$kind-soft-$seed.png
        tex=art/painted/map/soft/$kind.png
        mkdir -p art/painted/map/soft
        cat > "$dir/prompt" <<PROMPT
Paint a seamless texture of $what seen straight down from directly above, filling the whole picture evenly from edge to edge, in the main colour of this picture. Painted with soft broad brush strokes: a gentle mottled mix of slightly lighter and slightly darker shades, with the small detail only hinted at by soft dabs of colour. No lines, no outlines, no curls, no squiggles, no veins, no repeating pattern, no objects, no flowers, no horizon, no perspective, no text.
PROMPT
    elif [ "$mode" = plain ]; then
        s=art/seeds/map/plain/$kind.png
        out=art/painted/map/raw/$kind-plain-$seed.png
        tex=art/painted/map/plain/$kind.png
        mkdir -p art/painted/map/plain
        cat > "$dir/prompt" <<PROMPT
Paint a seamless ground texture of $what, seen straight down from directly above, filling the whole picture evenly from edge to edge, in the main colour of this picture. A rich hand-painted fantasy storybook style with soft natural shading and fine painted detail, small even detail all over, nothing large standing out, no objects, no horizon, no perspective, no shadows of things, no text.
PROMPT
    else
        s=art/seeds/map/$kind.png
        out=art/painted/map/raw/$kind-$seed.png
        tex=art/painted/map/$kind.png
        cat > "$dir/prompt" <<PROMPT
Repaint this pixel-art game ground as a detailed hand-painted texture of $what, seen straight down from above, in a rich painted fantasy storybook style: soft natural shading and fine painted detail, no pixels, no hard outlines. Keep the same colours and the same overall pattern. The texture fills the whole picture evenly from edge to edge, with nothing standing out, no objects, no horizon, no shadows of things, no text.
PROMPT
    fi
    if [ ! -f "$s" ]; then
        "$dir/maptiles" seed "$region" "$kind" "$s"
        # plain, soft and felt start from one flat colour: the ground's average
        [ "$mode" = copy ] || "$dir/maptiles" calm "$s" "$s" 0 0
    fi
    if [ ! -f "$out" ]; then
        ${PAINT:-python3 -I utility/sprites/drawthings.py} "$s" "$out" "$dir/prompt" "$seed" 1024 < /dev/null
    fi
    [ "$kind" = longgrass ] && tex=${tex%.png}-blades.png
    # a busy texture (stones, the carpet's rings) shows a wide cross-fade as a blur or doubled, so
    # its band is narrow
    band=256; [ "$kind" = stones ] && band=48; [ "$kind" = carpet ] && band=48; [ "$kind" = stars ] && band=48; [ "$kind" = bluebrick ] && band=48; [ "$kind" = dungeonwall ] && band=48; [ "$kind" = setts ] && band=48
    "$dir/maptiles" seamless "$out" "$tex" $band
    # Draw Things paints water with strong swirls and glints; this keeps them faint
    [ "$kind" = water ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.9
    # soft grass comes out light and in wide arcs; fainter arcs, in a muted green that suits the
    # game's dark shadows
    [ "$kind" = grass ] && [ "$mode" = soft ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.7 4a8431
    # felt comes out flat with a faint grain and shades from top to bottom: even, grain stronger,
    # in a colour that suits the game (a muted green; the swamp's mud)
    if [ "$mode" = felt ]; then
        [ "$kind" = grass ] && "$dir/maptiles" calm "$tex" "$tex" 0.2 3.5 4a8431
        [ "$kind" = swamp ] && "$dir/maptiles" calm "$tex" "$tex" 0.2 3.5 18181f
        [ "$kind" = cavefloor ] && "$dir/maptiles" calm "$tex" "$tex" 0.2 3.5 333333
    fi
    # the tiled floors come out with glowing veins, glare and slab seams: faint, in the colours of
    # the tiles they fill
    if [ "$mode" = plain ]; then
        [ "$kind" = greenmarble ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.3 009a00
        [ "$kind" = bluemarble ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.3 1a3bee
        [ "$kind" = sandstone ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.3 f6bb66
        [ "$kind" = redmarble ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.3 e63300
        [ "$kind" = bluebrick ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.3 1530c0
        [ "$kind" = dungeonwall ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.3 2c2c3a
        # the roofs' slabs in the grey of the keep's painting (things.txt)
        [ "$kind" = slabs ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.3 898c88
        # the wooden roofs of set 360's timber halls in their boards' tan
        [ "$kind" = boards ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.3 ddbb88
        [ "$kind" = clay ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.3 994411
        [ "$kind" = paving ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.3 eeaa55
        [ "$kind" = rock ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.5 bb6633
        [ "$kind" = setts ] && "$dir/maptiles" calm "$tex" "$tex" 0.3 0.6 7a7a8b
    fi
    # cobbles painted at 1024 are as big as a person on the map; half that fits the houses
    [ "$kind" = road ] && "$dir/maptiles" shrink "$tex" "$tex" 2
    # the desert's big dunes faint, the swamp's wet glints faint, the stones the game's blue-grey,
    # the lava redder, each in the average colour of its tiles
    if [ "$mode" = copy ]; then
        [ "$kind" = desert ] && "$dir/maptiles" calm "$tex" "$tex" 0.25 0.5 f3b964
        [ "$kind" = swamp ] && "$dir/maptiles" calm "$tex" "$tex" 0.5 0.3 18181f
        [ "$kind" = stones ] && "$dir/maptiles" calm "$tex" "$tex" 1 1 3a3a48
        # lava: less of its black rock, so it reads as molten
        [ "$kind" = lava ] && "$dir/maptiles" calm "$tex" "$tex" 0.6 0.8 d84010
    fi
done <<'KINDS'
grass|short green meadow grass, a lawn of small blades
longgrass|tall thick dark green grass in tufts, long blades
water|deep blue water with gentle ripples and small light glints
sand|pale golden sand, fine and slightly rippled
field|a farm field of brown ploughed soil in straight rows with small green crop plants along each row
path|a pale beaten dirt path of dry packed earth
road|an old road of rounded brown and orange cobblestones fitted closely together
snow|deep soft snow, white with pale blue shadows in gentle drifts
swamp|dark wet swamp mud, nearly black, with a few tiny green specks of moss
desert|golden orange desert sand in fine wind ripples and soft low dunes
stones|barren rocky ground of grey stones and pebbles packed closely together with dark gaps
lava|glowing molten lava, bright red and orange, with yellow-hot cracks and patches of black cooled rock
planks|a wooden floor of long narrow planks laid diagonally, warm orange-brown wood with fine grain
cavefloor|the rough dark grey stone floor of a cave, uneven matte rock and packed grit with scattered small pebbles, evenly lit, no circles, no swirls, no stars
greenmarble|a polished dark green marble floor, deep green with soft lighter green clouding and the faintest fine veins
bluemarble|a polished blue marble floor, rich royal blue with soft lighter blue clouding
carpet|a deep red woven wool carpet with a fine, even, all-over pattern of small orange and golden rings set in neat rows, soft wool pile
stars|deep dark space seen far off, nearly black with a faint deep blue haze, and only a sparse scattering of very tiny dim blue stars, far apart and unevenly spaced
redmarble|a polished red marble floor, rich red and orange with soft lighter clouding and the faintest fine gold veins
bluebrick|a floor of small glossy deep blue glazed bricks laid in neat rows, deep royal blue with lighter blue sheen and dark blue joints
dungeonwall|the flat top of a thick dungeon wall built of dark slate-grey carved stone blocks of different sizes fitted closely together, each block with a faintly bevelled edge and fine chisel marks, deep black joints between them, cold blue-grey tint
sandstone|a smooth worn sandstone floor, warm pale tan stone with a fine sandy grain and faint soft mottling
shingles|a log cabin roof of rough split wooden shingles in brown and orange, laid in neat overlapping rows
slabs|a flat roof of smooth worn grey stone, faintly weathered
boards|a flat roof of smooth pale wooden boards, light tan wood with a fine straight grain, faintly weathered
clay|a roof of dark reddish-brown baked clay, matte and faintly weathered, with soft mottling
paving|smooth warm orange-tan sandstone paving, faintly worn, with a fine sandy grain
canopy|a dense forest canopy seen from straight above, countless rounded leafy treetops packed tightly together, rich dark greens with deep shadows between the trees
setts|a town street paved with small square grey granite setts in neat straight rows, cool blue-grey stone with thin dark joints, worn smooth
rock|rough craggy brown-orange mountain rock, weathered stone with fine cracks and small ledges, matte
KINDS
# the dungeons' light band is their wall stone in its light grey
[ -f art/painted/map/dungeonwall.png ] && "$dir/maptiles" calm art/painted/map/dungeonwall.png art/painted/map/dungeonlit.png 1 1 7a7a8a
# the houses' doors are the plank floor's wood in their dark brown (borrowed, a kind is tinted by
# its colour against the planks' in the same tile set, and the towns' sets have no planks)
[ -f art/painted/map/planks.png ] && "$dir/maptiles" calm art/painted/map/planks.png art/painted/map/door.png 1 1 5a2a12
b=art/painted/map/longgrass-blades.png
[ -f "$b" ] && "$dir/maptiles" underlay "$b" art/painted/map/grass.png art/painted/map/longgrass.png
mkdir -p assets/hires/map
for f in art/painted/map/*.png; do case "$f" in */preview-* | *-blades.png) continue ;; esac; sips -Z 1024 "$f" --out "assets/hires/map/$(basename "$f")" > /dev/null; done
cp utility/sprites/mapkinds.txt assets/hires/map/kinds.txt
rm -r "$dir"
