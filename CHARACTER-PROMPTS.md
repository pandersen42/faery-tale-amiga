# Prompts for redrawing the characters

Prompts for redrawing this port's character sprites at a higher resolution with an image
generator, using the existing sprites as the seed. They follow the way the Steampunk Space art was
made: paintings from ChatGPT on plain white, cut apart afterwards by tools.

Personal use only: the original artwork belongs to the 1987 game, and anything made from it does
too.

## Before the art can be used

The game can't draw high-resolution sprites yet. Its sprites are 16×32 pixels in a 32-colour
palette. New art needs two pieces of work in the port:

- **An engine change** to draw full-colour sprites at 4× while keeping the original footprint for
  walls, doors and walking behind scenery.
- **A frame-packing step.** Steampunk Space's cutter (`Tools/makeFlagshipSprite.swift`) separates
  a sheet into its subjects correctly, in rows from the top and left to right. But it crops each
  one close, so the frames come out different sizes. Tested on Julian's eight walking frames, they
  came out between 104 and 128 pixels wide, which would make the animation jitter. Each cut frame
  has to go back into a fixed cell, lined up by the feet and the middle of the body.

Try one sheet first, Julian walking south, before doing the rest.

## Making a seed image

`utility/sprites/seedsheet.c` takes frames from a sheet in `assets/`, enlarges them with no
smoothing, and lays them out in a grid on white with wide gutters: the layout the cutter needs.

```bash
gcc -O2 $(sdl2-config --cflags) utility/sprites/seedsheet.c $(sdl2-config --libs) -lSDL2_image -o /tmp/seedsheet
```

```bash
/tmp/seedsheet assets/shape_0_Julian_16x32_x67.png julian-south.png 16 32 0 8 4 8 96
```

The arguments, in order: the sheet, the output, the frame width and height, the first frame, how
many frames, columns, zoom and gutter. That example is Julian's eight frames walking south, four
across and two down, at 8×, with 96-pixel gutters: a 992×800 image.

The sheets in `assets/` are named `shape_<n>_<name>_<width>x<height>_x<frames>.png`, with the
frames stacked from top to bottom. On the three brothers' sheets:

| Frames | Animation |
| --- | --- |
| 0–7 | Walking south |
| 8–15 | Walking west |
| 16–23 | Walking north |
| 24–31 | Walking east |
| 32 onwards | Fighting, shooting, falling and dying |

Enemy sheets hold two creatures each, alternating or in blocks. Make a seed of the whole sheet
first to see which frames are which.

## How to generate a sheet

1. **Upload the seed image to ChatGPT** and use the sheet prompt below, with the character's
   description filled in.
2. **One animation per sheet**, eight frames at most. More cells come out cramped, and the style
   drifts from cell to cell.
3. **Keep the first sheet you like and edit it for the rest.** For the next direction, give back
   that image together with the next seed, and ask for the same character in the new poses. A
   fresh request draws a slightly different person.
4. **Check before cutting:**
   - nothing touches between cells: an arm, sword or shadow reaching into the next cell joins the
     two;
   - the frames are in the seed's order;
   - there is no lettering or numbering;
   - the feet stand at the same height in every cell of a row.
5. **Cut the sheet:** `makeFlagshipSprite` with the subject number, counting from 0. Then use
   `clearSmoke` with `0.1` if the shadow under the feet comes out solid grey; it makes the lowest
   tenth translucent. Both tools are in `~/work/git/Games/SteampunkSpace/Tools/`, and their
   comments give the commands.

## The sheet prompt

Fill in **[character]** and **[action]** from the lists below.

> A sheet of eight painted figures on a plain white background, arranged exactly as in the
> reference image: four across and two down, each figure whole and separate in its own cell, with
> wide white gaps between them and round the edge, nothing touching or overlapping, no text, no
> labels, no numbers, no grid lines, no frames. Every figure is the same character:
> **[character]**. Each cell shows **[action]**, in the same pose, facing and size as the figure
> in the same place in the reference image, so the eight cells still form one smooth animation.
> Seen from above at a three-quarter angle, as in the reference. Full body with the feet at the
> same height in every cell, and a small soft shadow under the feet. One consistent style: crisp
> clean outlines, strong readable silhouette, soft cel shading, lit from the upper left, rich
> colours close to the reference's. Detailed, but clear when shown small.

**If the figures drift from the reference poses:** add "trace the reference figures' outlines:
the same arms and legs in the same places, only drawn with more detail".

**If it comes out as a scene:** add "no ground, no grass, no scenery, only the figures on white".

Steampunk Space's art guide says a strong silhouette matters more than fine detail at small
sizes. That applies even more here, since each frame is shown at 64×128 points.

## Julian's walk, direction by direction

The south walk is painted and in the game (`assets/hires/shape_0_Julian_frames_0-7.png`). The seed
sheets for all four directions are in `art/seeds/` (`julian-south.png`, `julian-west.png`,
`julian-north.png`, `julian-east.png`).

For each remaining direction, give ChatGPT **two images**: the painted south sheet, as the
character reference, and that direction's seed sheet. Then paste the prompt.

**West** (frames 8–15, `julian-west.png`):

> The first image is a finished sheet of a character; the second is a seed sheet of new poses.
> Paint a new sheet of the same young man, with the same face, hair, red tunic, belt, grey
> trousers and two-tone boots, and in exactly the same painted style, size and lighting as the
> first image. Arrange it exactly as the second image: four across and two down, each figure whole
> and separate in its own cell, with wide white gaps between them and round the edge, nothing
> touching or overlapping, no text, no labels, no numbers, no grid lines, no frames. Each cell shows
> him walking to the left, seen in profile from slightly above, in the same pose and size as the
> figure in the same place in the second image, so the eight cells form one smooth walk cycle. Feet
> at the same height in every cell, with a small soft shadow under them, on a plain white
> background.

**North** (frames 16–23, `julian-north.png`): the same prompt, with "walking to the left, seen in
profile from slightly above" changed to **"walking away from the viewer, seen from behind and
slightly above, his face hidden, only the back of his head and hair showing"**.

**East** (frames 24–31, `julian-east.png`): the same prompt, with that phrase changed to
**"walking to the right, seen in profile from slightly above"**.

If ChatGPT returns the same south-facing poses again, add: "Follow the second image's poses, not
the first's: the first image only shows what he looks like."

Save each result in Downloads; the packing tool and the game take it from there.

## Characters

The descriptions say what each sprite shows, in plain words, for **[character]**.

### The heroes

- **Julian** (`shape_0_Julian`): "a young man with black shoulder-length hair, a long-sleeved red
  tunic, a wide black leather belt, grey trousers and tan leather boots".
- **Phillip** (`shape_1_Phillip`): "a young man with brown hair, a blue tunic with a red sash at
  the waist, grey trousers and tall blue boots".
- **Kevin** (`shape_2_Kevin`): "a slim young man with fair blond hair, a yellow tunic, grey
  trousers and yellow boots".

**[action]** for the hero frames:

| Frames | [action] |
| --- | --- |
| Walking | "one step of a walk cycle toward the viewer" (or away, to the left, to the right) |
| Fighting | "one moment of a sword swing" |
| Shooting | "drawing and loosing a bow" |
| Dying | "falling to the ground" |

### Enemies

- **Hooded brutes** (`shape_6_Ogre`, two variants): "a hulking hooded brute with glowing yellow
  eyes, dark grey padded armour with brown leather straps, heavy fists". Paint the brown variant
  as an edit of the grey one.
- **Wraith** (`shape_7_Ghost`): "a tall wraith in a flowing black hooded robe, its face hidden
  except two glowing white eyes". Its attack frames: "crackling blue lightning round its hands".
- **Skeleton** (`shape_7_Ghost`): "a skeleton warrior of pale bones with hollow eye sockets".
- **Dark knight** (`shape_8_DKnight-Spiders`): "a knight in black and midnight-blue plate armour
  with a closed helm and steel highlights".
- **Giant spider** (`shape_8_DKnight-Spiders`): "a giant black spider with red markings, eight
  jointed legs". Use "seen from above" instead of the three-quarter view.
- **Snake** (`shape_8_DKnight-Spiders`): "a thin red serpent with an orange belly".
- **Sorcerer** (`shape_9_Necro-Farmer-Loraii`): "a gaunt sorcerer in a long black robe trimmed
  with red and gold, a grey hood".
- **Farmer** (`shape_9_Necro-Farmer-Loraii`): "a sturdy farmer in a green shirt, brown trousers
  and leather boots". This sheet also holds spell effects (cubes, pyramids, sparks); leave those
  as they are.
- **Dragon** (`shape_10_Dragon`, 48×40, 5 frames): "a large orange and bronze dragon with broad
  leathery wings and a long curved neck, coiled on a pile of grey rocks". Use five cells in one
  row.

### People in the towns

These sheets have 8 frames each, mostly standing. Seed the whole sheet; each cell is a different
person or pose, so describe each cell in order instead of using one **[character]**.

- **`shape_13_Wizard-Priest`:** "an old wizard with a long white beard, a brown hooded robe and a
  wooden staff", then "an elderly priest with grey hair, a black robe and a red sash".
- **`shape_14_Royal-Set`:** "a palace guard in green livery with a tall halberd", "a young woman
  with long light-brown hair in a pale blue gown", "a man in a dark navy coat", "a woman in a pale
  blue and white gown with a long veil".
- **`shape_15_Bartender`:** "a grey-haired innkeeper in an orange shirt and green trousers".
- **`shape_16_Witch`:** "an old witch with a green face, a grey hooded cloak over black robes". This
  sheet also holds fire frames, which are better left as they are.
- **`shape_17_Ranger-Beggar`:** "a ranger in a dark green hooded cloak over a blue tunic", then "a
  beggar in ragged grey robes sitting cross-legged".

### Creatures you ride

These are seen from directly above. Replace "seen from above at a three-quarter angle" in the
sheet prompt with "seen from directly above".

- **Giant bird** (`shape_11_Bird`, 64×64, 8 frames): "a giant golden eagle with fiery orange and
  yellow feathers, wings spread".
- **Sea turtle** (`shape_5_Turtle`, 32×32, 16 frames, two sheets of eight): "a giant sea turtle
  with a grey stone-patterned shell and green flippers, small white splashes round it". The
  splashes are separate specks; the cutter joins them to the nearest turtle, so keep the gutters
  wide.
- **Raft** (`shape_4_Raft`, 32×32, 2 frames): "a small raft of wooden logs lashed with rope".

## Not covered

- **`shape_3_Objects`:** 116 small 16×16 items such as keys, weapons, food and gold. These need a
  prompt per item and a sheet layout of their own: a separate job.
- **`shape_12_Snake-Salamander`:** in this port it shows frames of the red-tunic hero, so its file
  probably holds different art from its name. Check it before redrawing it.
