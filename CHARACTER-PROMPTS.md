# Prompts for redrawing the characters

Prompts for an image generator, to redraw this port's character sprites at a higher resolution.
Each one uses the existing sprite as the seed image (image-to-image), so the pose, outline and
colours stay close to the original and the animation still lines up.

Personal use only: the original artwork belongs to the 1987 game, and anything made from it does
too.

## How to use them

1. **Pick a tool that takes a seed image.** A local Stable Diffusion setup (SDXL, through
   ComfyUI, Automatic1111 or Draw Things on the Mac) works best, because it gives you
   image-to-image, ControlNet and a fixed seed. Hosted generators that accept a reference image
   work too, with less control.
2. **Make the seed image.** Take a row of frames from the sprite sheet in `assets/`, for
   example the 8 walking frames for one direction, and enlarge it **8×** with *nearest
   neighbour* (no smoothing), on a flat magenta (#FF00FF) background. One 16×32 frame becomes
   128×256; a row of 8 becomes 1024×256.
3. **Generate a whole row at once, not one frame at a time.** Frames generated together come
   out looking like the same person; frames generated separately drift.
4. **Settings to start from:**
   - image-to-image strength (denoising) **0.35–0.5**: lower keeps the original closer, higher
     adds more detail but starts to change the pose;
   - ControlNet *tile* or *lineart* on the seed image, weight about 0.6, to hold the outline;
   - a fixed seed, the same for every row of the same character;
   - once one row looks right, use it as a style reference (IP-Adapter) for the other rows.
5. **Clean up.** Remove the magenta background, check each frame against the original for the
   position of the feet and shadow, and cut the row back into frames.

The sheets in `assets/` are named `shape_<n>_<name>_<width>x<height>_x<frames>.png`, with the
frames stacked from top to bottom. On the three brothers' sheets, frames 0–7 walk south, 8–15
west, 16–23 north and 24–31 east; the rest are fighting, shooting, falling and death frames.

The game can't load high-resolution sprites yet. Its sprites are 16×32 pixels in a 32-colour
palette, so new art will need an engine change to draw full-colour sprites at 4× while keeping the
same footprint for collisions and for walking behind scenery.

## Style

Add this style block to the end of every prompt. Style A suits the smoothing filter on the
backgrounds; style B is a bigger change and only fits if the backgrounds are redone too.

**Style A — detailed pixel art (recommended):**

> detailed high-resolution pixel art, crisp clean outlines, limited palette, soft cel shading, top-down three-quarter view as in a classic isometric adventure game, full body, single character, centred, flat magenta background, consistent character across all frames

**Style B — painted:**

> hand-painted fantasy illustration, storybook style, gouache textures, soft rim light, top-down three-quarter view, full body, single character, centred, flat magenta background, consistent character across all frames

**Negative prompt (both styles):**

> blurry, photo, 3D render, extra limbs, extra fingers, cropped, text, watermark, signature, frame, border, multiple characters in one frame, background scenery, cast shadow on background, gradient background

## The heroes

**Julian** (`shape_0_Julian`), the eldest brother:

> a young man adventurer with black shoulder-length hair, red tunic with long sleeves, wide black leather belt, grey trousers, tan leather boots, walking, sword at his side

**Phillip** (`shape_1_Phillip`), the middle brother:

> a young man adventurer with brown hair, blue tunic, red cloth sash at the waist, grey trousers, tall blue boots, walking

**Kevin** (`shape_2_Kevin`), the youngest brother:

> a young man adventurer with fair blond hair, yellow-gold tunic, grey trousers, yellow boots, slim build, walking

For fighting frames, add *swinging a short sword* (or *drawing a bow* for the shooting frames).
For the death frames, add *falling backwards* or *lying on the ground*.

## Enemies

**Hooded brutes** (`shape_6_Ogre`): two variants, dark grey and brown.

> a hulking hooded brute with glowing yellow eyes in a dark hood, dark grey padded armour with brown leather straps, heavy fists, menacing stance

**Wraith and skeleton** (`shape_7_Ghost`): the sheet holds both.

> a tall wraith in a flowing black hooded robe, face hidden in shadow except two glowing white eyes, crackling blue lightning around its hands

> a skeleton warrior, pale bones, hollow eye sockets, walking with a rattling gait

**Dark knight, spider and snake** (`shape_8_DKnight-Spiders`): three creatures share this sheet.

> a knight in black and midnight-blue plate armour with a closed helm, steel highlights, sword raised

> a giant black spider with red markings on its back, eight jointed legs, seen from above at an angle

> a thin red serpent with an orange belly, coiling and striking

**Sorcerer and farmer** (`shape_9_Necro-Farmer-Loraii`): this sheet also holds spell effects
(cubes, pyramids, sparks), which are better left as they are.

> an evil sorcerer in a long black robe trimmed with red and gold, grey hood, gaunt grey face, commanding pose

> a farmer in a green shirt and brown trousers, plain leather boots, sturdy build

**Dragon** (`shape_10_Dragon`, 48×40, 5 frames):

> a large orange and bronze dragon with broad leathery wings, long curved neck, coiled on a pile of grey rocks, breathing, seen from above at an angle

## People in the towns

These sheets are 8 frames each, mostly standing figures.

**Wizard and priest** (`shape_13_Wizard-Priest`):

> an old wizard with a long white beard, brown hooded robe, wooden staff

> an elderly priest with grey hair, black robe, red sash, hands clasped

**Royal court** (`shape_14_Royal-Set`):

> a palace guard in green livery holding a tall halberd

> a young princess with long light-brown hair in a pale blue gown

> a nobleman in a dark navy coat and grey hair

> a queen in a pale blue and white gown with a long veil

**Bartender** (`shape_15_Bartender`):

> a grey-haired innkeeper in an orange shirt and green trousers, friendly, wiping a mug

**Witch** (`shape_16_Witch`):

> an old witch with a green face, grey hooded cloak over black robes, hunched, crooked fingers

**Ranger and beggar** (`shape_17_Ranger-Beggar`):

> a ranger in a dark green hooded cloak over a blue tunic, alert stance

> a beggar in ragged grey robes sitting cross-legged on the ground, holding out a hand

## Creatures you ride

**Giant bird** (`shape_11_Bird`, 64×64, seen from directly above):

> a giant golden eagle with fiery orange and yellow feathers, wings spread wide, seen from directly above, soaring

**Sea turtle** (`shape_5_Turtle`, 32×32, seen from directly above):

> a giant sea turtle with a grey stone-patterned shell and green flippers, swimming, small white splashes, seen from directly above

**Raft** (`shape_4_Raft`, 32×32):

> a small raft of lashed wooden logs tied with rope, seen from directly above, floating

## Not covered here

- `shape_3_Objects` (116 small 16×16 items such as keys, weapons, food and gold) needs a prompt
  per item, which is a separate job.
- `shape_12_Snake-Salamander` shows frames of the red-tunic hero in this port, so its file
  probably holds different art from its name; check it before redrawing it.
