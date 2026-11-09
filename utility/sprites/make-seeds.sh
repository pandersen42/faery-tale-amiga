#!/bin/sh
# make-seeds.sh - makes every seed sheet in art/seeds/, one folder per collection
#
# Each seed is a few frames of one sprite sheet in assets/, enlarged with no
# smoothing and laid out on white with wide gutters (see seedsheet.c and
# CHARACTER-PROMPTS.md). Run from the repo root:
#   sh utility/sprites/make-seeds.sh

set -e
cd "$(dirname "$0")/../.."

tool=$(mktemp -d)/seedsheet
gcc -O2 $(sdl2-config --cflags) utility/sprites/seedsheet.c $(sdl2-config --libs) -lSDL2_image -o "$tool"

seed() # sheet out frame_w frame_h frames columns zoom
{
    mkdir -p "$(dirname "art/seeds/$2")"
    case "$5" in *,*) count=0 ;; *) count=1 ;; esac
    "$tool" "assets/$1" "art/seeds/$2" "$3" "$4" "$5" $count "$6" "$7" 96 > /dev/null
    echo "art/seeds/$2"
}

# frames n, n+2, n+4, n+6: one of the two creatures that share an enemy sheet
alt4() { echo "$1,$(($1 + 2)),$(($1 + 4)),$(($1 + 6))"; }

# --- brothers: walking (8 frames a direction) and fighting (7) -------------
for b in 0_Julian 1_Phillip 2_Kevin; do
    name=$(echo "${b#*_}" | tr 'A-Z' 'a-z')
    sheet=shape_${b}_16x32_x67.png
    seed $sheet brothers/$name-south.png 16 32 0,1,2,3,4,5,6,7 4 8
    seed $sheet brothers/$name-west.png 16 32 8,9,10,11,12,13,14,15 4 8
    seed $sheet brothers/$name-north.png 16 32 16,17,18,19,20,21,22,23 4 8
    seed $sheet brothers/$name-east.png 16 32 24,25,26,27,28,29,30,31 4 8
    seed $sheet brothers/$name-fight-south.png 16 32 32,33,34,35,36,37,38 4 8
    seed $sheet brothers/$name-fight-west.png 16 32 40,41,42,43,44,45,46 4 8
    seed $sheet brothers/$name-fight-north.png 16 32 48,49,50,51,52,53,54 4 8
    seed $sheet brothers/$name-fight-east.png 16 32 56,57,58,59,60,61,62 4 8
    seed $sheet brothers/$name-falling.png 16 32 39,47,55,63,64,65,66 4 8
done

# --- weapons and missiles (objects sheet, 16x16) --------------------------
obj=shape_3_Objects_16x16_x116.png
seed $obj weapons/dirk.png 16 16 64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79 4 8
seed $obj weapons/mace.png 16 16 32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47 4 8
seed $obj weapons/sword.png 16 16 48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63 4 8
seed $obj weapons/bow.png 16 16 80,81,82,83,84,85,86,87 4 8
seed $obj weapons/wand.png 16 16 103,104,105,106,107,108,109,110 4 8
seed $obj weapons/arrows.png 16 16 0,1,2,3,4,5,6,7 4 8
seed $obj weapons/bolts.png 16 16 89,90,91,92,93,94,95,96 4 8
seed $obj weapons/bolt-burst.png 16 16 88 1 8

# --- objects: everything else on the objects sheet -------------------------
seed $obj objects/items-08-15.png 16 16 8,9,10,11,12,13,14,15 4 8
seed $obj objects/items-16-23.png 16 16 16,17,18,19,20,21,22,23 4 8
seed $obj objects/items-24-31.png 16 16 24,25,26,27,28,29,30,31 4 8
seed $obj objects/items-99-102.png 16 16 99,100,101,102 4 8
seed $obj objects/items-111-115.png 16 16 111,112,113,114,115 4 8

# --- enemies ----------------------------------------------------------------
# The enemy sheets share the brothers' layout, but each holds two creatures on
# alternate frames: walking has four frames a direction, not eight.
enemy() # sheet creature first_frame(0 or 1)
{
    i=0
    for d in south west north east; do
        seed $1 enemies/$2-walk-$d.png 16 32 "$(alt4 $(($3 + i * 8)))" 4 8
        i=$((i + 1))
    done
}

ogre=shape_6_Ogre_16x32_x64.png
enemy $ogre ogre-grey 0
enemy $ogre ogre-brown 1
for c in grey:0 brown:1; do
    v=${c#*:}
    i=0
    for d in south west north east; do
        seed $ogre enemies/ogre-${c%:*}-fight-$d.png 16 32 "$(alt4 $((32 + v + i * 8)))" 4 8
        i=$((i + 1))
    done
done

ghost=shape_7_Ghost_16x32_x64.png
enemy $ghost wraith 0
enemy $ghost skeleton 1
seed $ghost enemies/wraith-fight.png 16 32 32,34,40,42,48,50,56,58 4 8
seed $ghost enemies/skeleton-fight.png 16 32 33,35,41,43,49,51,57,59 4 8
seed $ghost enemies/ghost-sheet-brute-walk.png 16 32 36,37,44,45,52,53,60,61 4 8
seed $ghost enemies/wraith-skeleton-endings.png 16 32 38,39,46,47,54,55,62,63 4 8

dk=shape_8_DKnight-Spiders_16x32_x64.png
enemy $dk spider 0
enemy $dk dark-knight 1
seed $dk enemies/spider-fight.png 16 32 32,34,40,42,48,50,56,58 4 8
seed $dk enemies/dark-knight-fight.png 16 32 33,35,41,43,49,51,57,59 4 8
seed $dk enemies/snake.png 16 32 36,37,44,45,52,53,60,61 4 8
seed $dk enemies/snake-more.png 16 32 39,47,55,63 4 8
seed $dk enemies/spider-endings.png 16 32 38,46,54,62 4 8

nf=shape_9_Necro-Farmer-Loraii_16x32_x64.png
enemy $nf farmer 0
enemy $nf necromancer 1
seed $nf enemies/necromancer-fight.png 16 32 33,35,41,43,49,51,57,59 4 8
seed $nf enemies/farmer-endings.png 16 32 38,46,54,62 4 8
seed $nf enemies/spell-shapes.png 16 32 40,42,44,45,48,50,52,53 4 8
seed $nf enemies/spell-sparks.png 16 32 37,47,63 4 8
seed $nf enemies/spell-brothers.png 16 32 32,36,39,55,56 4 8
seed $nf enemies/spell-brothers-small.png 16 32 34,58,60,61 4 8

seed shape_10_Dragon_48x40_x5.png enemies/dragon.png 48 40 0,1,2,3,4 3 6

# --- people in the towns -----------------------------------------------------
seed shape_13_Wizard-Priest_16x32_x8.png townsfolk/wizard-priest.png 16 32 0,1,2,4,5,6,7 4 8
seed shape_14_Royal-Set_16x32_x8.png townsfolk/royal-set.png 16 32 0,1,2,3,4,5,6,7 4 8
seed shape_15_Bartender_16x32_x8.png townsfolk/bartender.png 16 32 0,1,2,3,4,5,6,7 4 8
seed shape_16_Witch_16x32_x8.png townsfolk/witch.png 16 32 0,1,2,3,4,5,6,7 4 8
seed shape_17_Ranger-Beggar_16x32_x8.png townsfolk/ranger-beggar.png 16 32 0,1,2,3,4,5,6,7 4 8

# --- things to ride ----------------------------------------------------------
seed shape_5_Turtle_32x32_x16.png mounts/turtle-0-7.png 32 32 0,1,2,3,4,5,6,7 4 6
seed shape_5_Turtle_32x32_x16.png mounts/turtle-8-15.png 32 32 8,9,10,11,12,13,14,15 4 6
seed shape_4_Raft_32x32_x2.png mounts/raft-swan.png 32 32 0,1 2 6
seed shape_11_Bird_64x64_x8.png mounts/bird.png 64 64 0,1,2,3,4,5,6,7 4 4

rm -rf "$(dirname "$tool")"
