# Prompts for redrawing the characters

Prompts for redrawing this port's sprites at a higher resolution with ChatGPT, using the existing
sprites as the seed. Every prompt below is complete: upload the images it lists, paste the text
block as it is, and send.

Personal use only: the original artwork belongs to the 1987 game, and anything made from it does
too.

## How it works

1. **Upload the images** listed above the prompt, in the order given. Seed sheets are in
   `art/seeds/`, one folder per collection; finished sheets are in `art/painted/`, in the same
   folders.
2. **Paste the prompt** from its text block, unchanged.
3. **Check the result** before saving it:
   - nothing touches between cells: an arm, weapon or shadow reaching into the next cell joins the
     two;
   - the figures are in the seed's order, with the seed's poses;
   - there is no lettering or numbering;
   - the feet stand at the same height in every cell of a row.
4. **Save it in Downloads**, under the name given above the prompt. The packing tool
   (`utility/sprites/packframes.c`) cuts it into frames, lines each one up with the original
   sprite, and writes it to `assets/hires/`; the game then draws it in place of the original. F10
   in the game switches the painted frames on and off.
5. **The finished sheet is kept** in `art/painted/`, under the same name. Later prompts use it as
   the character reference, which keeps the character looking the same from sheet to sheet.
6. **The prompt is marked done** once its sheet is kept: a line under the prompt's title says
   **Done**, with the date and time the sheet was saved in Downloads, for example
   "**Done:** 8 November 2026, 20:41". Search for "Done:" to see what is finished.

### If the result is wrong

Send one of these as a follow-up message, with no new images.

**The poses copy the first image instead of the seed:**

```text
Paint it again, following the second image's poses exactly: the same arms and legs in the same
places in every cell. The first image only shows what he looks like.
```

**The figures drift from the seed's poses:**

```text
Paint it again and trace the seed figures' outlines: the same arms and legs in the same places,
only drawn with more detail.
```

**It came out as a scene:**

```text
Paint it again with no ground, no grass and no scenery: only the figures on a plain white
background.
```

**Cells touch or overlap:**

```text
Paint it again with every figure smaller in its cell and wider white gaps between them, so that
nothing touches.
```

**A fighting sheet has a weapon in it:**

```text
Paint the same image again with every weapon removed and the fists left empty, gripping nothing.
```

**A fighting sheet has a figure in the empty place:**

```text
Paint the same image again with the last place on the bottom row left blank white.
```

## The brothers

All three brothers' sheets (`assets/shape_0_Julian_16x32_x67.png`, `shape_1_Phillip`,
`shape_2_Kevin`) have the same layout. Their seeds are in `art/seeds/brothers/`:

| Seed | Sheet frames | Cells |
| --- | --- | --- |
| `<name>-south.png`, `-west`, `-north`, `-east` | 0–7, 8–15, 16–23, 24–31 | 8 |
| `<name>-fight-south.png`, `-west`, `-north`, `-east` | 32–38, 40–46, 48–54, 56–62 | 7 |
| `<name>-falling.png` | 39, 47, 55, 63, 64–66 | 7 |

The fighting sheets have seven cells: five swinging a weapon and two shooting a bow, with the
eighth place left empty. The game draws the weapon separately, so it can show whichever one the
brother carries: **the painted figures hold no weapon**, or he would appear to hold two.

**Order:** each brother's walking sheets come first, starting with south, since every later sheet
uses an earlier one as its character reference. Phillip's and Kevin's south walks use Julian's as
the style reference, which keeps the three brothers looking like one set.

| Brother | Walking | Fighting |
| --- | --- | --- |
| Julian | Done: all four directions, in `art/painted/brothers/` and in the game | To do |
| Phillip | To do | To do |
| Kevin | To do | To do |

### Julian fighting

**Julian fighting south** (sheet frames 32–38). Upload `art/painted/brothers/julian-south.png`, then `art/seeds/brothers/julian-fight-south.png`. Save it in Downloads as `julian-fight-south.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with black shoulder-length hair, a long-
sleeved red tunic, a wide dark leather belt, grey trousers and tan leather boots, with the same
face, hair and clothes, and in exactly the same painted style, size and lighting as the first
image. Arrange it exactly as the second image: four figures on the top row and three on the
bottom row, with the last place on the bottom row left blank white, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him fighting, facing the viewer, seen from the front and slightly above, in the
same pose and size as the figure in the same place in the second image: the first five figures
swing a weapon from low to high, and the last two hold their arms out straight to shoot a bow.
Follow the second image's poses, not the first's: the first image only shows what he looks like.

His hands are empty: no sword, no dagger, no mace, no bow, no arrow, no weapon of any kind.
Where a hand would hold a weapon, it is a closed fist gripping nothing. Feet planted at the same
height in every cell, with a small soft shadow under them, on a plain white background.
```

**Julian fighting west** (sheet frames 40–46). Upload `art/painted/brothers/julian-west.png`, then `art/seeds/brothers/julian-fight-west.png`. Save it in Downloads as `julian-fight-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with black shoulder-length hair, a long-
sleeved red tunic, a wide dark leather belt, grey trousers and tan leather boots, with the same
face, hair and clothes, and in exactly the same painted style, size and lighting as the first
image. Arrange it exactly as the second image: four figures on the top row and three on the
bottom row, with the last place on the bottom row left blank white, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him fighting, facing to the left, seen in profile from slightly above, in the
same pose and size as the figure in the same place in the second image: the first five figures
swing a weapon from low to high, and the last two hold their arms out straight to shoot a bow.
Follow the second image's poses, not the first's: the first image only shows what he looks like.

His hands are empty: no sword, no dagger, no mace, no bow, no arrow, no weapon of any kind.
Where a hand would hold a weapon, it is a closed fist gripping nothing. Feet planted at the same
height in every cell, with a small soft shadow under them, on a plain white background.
```

**Julian fighting north** (sheet frames 48–54). Upload `art/painted/brothers/julian-north.png`, then `art/seeds/brothers/julian-fight-north.png`. Save it in Downloads as `julian-fight-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with black shoulder-length hair, a long-
sleeved red tunic, a wide dark leather belt, grey trousers and tan leather boots, with the same
face, hair and clothes, and in exactly the same painted style, size and lighting as the first
image. Arrange it exactly as the second image: four figures on the top row and three on the
bottom row, with the last place on the bottom row left blank white, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him fighting, facing away from the viewer, seen from behind and slightly above,
his face hidden, only the back of his head and hair showing, in the same pose and size as the
figure in the same place in the second image: the first five figures swing a weapon from low to
high, and the last two hold their arms out straight to shoot a bow. Follow the second image's
poses, not the first's: the first image only shows what he looks like.

His hands are empty: no sword, no dagger, no mace, no bow, no arrow, no weapon of any kind.
Where a hand would hold a weapon, it is a closed fist gripping nothing. Feet planted at the same
height in every cell, with a small soft shadow under them, on a plain white background.
```

**Julian fighting east** (sheet frames 56–62). Upload `art/painted/brothers/julian-east.png`, then `art/seeds/brothers/julian-fight-east.png`. Save it in Downloads as `julian-fight-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with black shoulder-length hair, a long-
sleeved red tunic, a wide dark leather belt, grey trousers and tan leather boots, with the same
face, hair and clothes, and in exactly the same painted style, size and lighting as the first
image. Arrange it exactly as the second image: four figures on the top row and three on the
bottom row, with the last place on the bottom row left blank white, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him fighting, facing to the right, seen in profile from slightly above, in the
same pose and size as the figure in the same place in the second image: the first five figures
swing a weapon from low to high, and the last two hold their arms out straight to shoot a bow.
Follow the second image's poses, not the first's: the first image only shows what he looks like.

His hands are empty: no sword, no dagger, no mace, no bow, no arrow, no weapon of any kind.
Where a hand would hold a weapon, it is a closed fist gripping nothing. Feet planted at the same
height in every cell, with a small soft shadow under them, on a plain white background.
```

### Phillip walking

**Phillip walking south** (sheet frames 0–7). Upload `art/painted/brothers/julian-south.png`, then `art/seeds/brothers/phillip-south.png`. Save it in Downloads as `phillip-south.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a young man with brown hair,
a blue tunic with a red sash at the waist, grey trousers and tall blue boots.

Paint a new sheet of that character, a young man with brown hair, a blue tunic with a red sash
at the waist, grey trousers and tall blue boots, in exactly the same painted style, size and
lighting as the first image, with the colours of the second image. Arrange it exactly as the
second image: four across and two down, each figure whole and separate in its own cell, with
wide white gaps between them and round the edge, nothing touching or overlapping, no text, no
labels, no numbers, no grid lines, no frames.

Each cell shows him walking toward the viewer, seen from the front and slightly above, in the
same pose and size as the figure in the same place in the second image, so the eight cells form
one smooth walk cycle. Follow the second image's poses and colours, not the first image's
character: the first image only shows the style. Feet at the same height in every cell, with a
small soft shadow under them, on a plain white background.
```

**Phillip walking west** (sheet frames 8–15). Upload `art/painted/brothers/phillip-south.png`, then `art/seeds/brothers/phillip-west.png`. Save it in Downloads as `phillip-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with brown hair, a blue tunic with a red
sash at the waist, grey trousers and tall blue boots, with the same face, hair and clothes, and
in exactly the same painted style, size and lighting as the first image. Arrange it exactly as
the second image: four across and two down, each figure whole and separate in its own cell, with
wide white gaps between them and round the edge, nothing touching or overlapping, no text, no
labels, no numbers, no grid lines, no frames.

Each cell shows him walking to the left, seen in profile from slightly above, in the same pose
and size as the figure in the same place in the second image, so the eight cells form one smooth
walk cycle. Follow the second image's poses, not the first's: the first image only shows what he
looks like. Feet at the same height in every cell, with a small soft shadow under them, on a
plain white background.
```

**Phillip walking north** (sheet frames 16–23). Upload `art/painted/brothers/phillip-south.png`, then `art/seeds/brothers/phillip-north.png`. Save it in Downloads as `phillip-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with brown hair, a blue tunic with a red
sash at the waist, grey trousers and tall blue boots, with the same face, hair and clothes, and
in exactly the same painted style, size and lighting as the first image. Arrange it exactly as
the second image: four across and two down, each figure whole and separate in its own cell, with
wide white gaps between them and round the edge, nothing touching or overlapping, no text, no
labels, no numbers, no grid lines, no frames.

Each cell shows him walking away from the viewer, seen from behind and slightly above, his face
hidden, only the back of his head and hair showing, in the same pose and size as the figure in
the same place in the second image, so the eight cells form one smooth walk cycle. Follow the
second image's poses, not the first's: the first image only shows what he looks like. Feet at
the same height in every cell, with a small soft shadow under them, on a plain white background.
```

**Phillip walking east** (sheet frames 24–31). Upload `art/painted/brothers/phillip-south.png`, then `art/seeds/brothers/phillip-east.png`. Save it in Downloads as `phillip-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with brown hair, a blue tunic with a red
sash at the waist, grey trousers and tall blue boots, with the same face, hair and clothes, and
in exactly the same painted style, size and lighting as the first image. Arrange it exactly as
the second image: four across and two down, each figure whole and separate in its own cell, with
wide white gaps between them and round the edge, nothing touching or overlapping, no text, no
labels, no numbers, no grid lines, no frames.

Each cell shows him walking to the right, seen in profile from slightly above, in the same pose
and size as the figure in the same place in the second image, so the eight cells form one smooth
walk cycle. Follow the second image's poses, not the first's: the first image only shows what he
looks like. Feet at the same height in every cell, with a small soft shadow under them, on a
plain white background.
```

### Phillip fighting

**Phillip fighting south** (sheet frames 32–38). Upload `art/painted/brothers/phillip-south.png`, then `art/seeds/brothers/phillip-fight-south.png`. Save it in Downloads as `phillip-fight-south.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with brown hair, a blue tunic with a red
sash at the waist, grey trousers and tall blue boots, with the same face, hair and clothes, and
in exactly the same painted style, size and lighting as the first image. Arrange it exactly as
the second image: four figures on the top row and three on the bottom row, with the last place
on the bottom row left blank white, each figure whole and separate in its own cell, with wide
white gaps between them and round the edge, nothing touching or overlapping, no text, no labels,
no numbers, no grid lines, no frames.

Each cell shows him fighting, facing the viewer, seen from the front and slightly above, in the
same pose and size as the figure in the same place in the second image: the first five figures
swing a weapon from low to high, and the last two hold their arms out straight to shoot a bow.
Follow the second image's poses, not the first's: the first image only shows what he looks like.

His hands are empty: no sword, no dagger, no mace, no bow, no arrow, no weapon of any kind.
Where a hand would hold a weapon, it is a closed fist gripping nothing. Feet planted at the same
height in every cell, with a small soft shadow under them, on a plain white background.
```

**Phillip fighting west** (sheet frames 40–46). Upload `art/painted/brothers/phillip-west.png`, then `art/seeds/brothers/phillip-fight-west.png`. Save it in Downloads as `phillip-fight-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with brown hair, a blue tunic with a red
sash at the waist, grey trousers and tall blue boots, with the same face, hair and clothes, and
in exactly the same painted style, size and lighting as the first image. Arrange it exactly as
the second image: four figures on the top row and three on the bottom row, with the last place
on the bottom row left blank white, each figure whole and separate in its own cell, with wide
white gaps between them and round the edge, nothing touching or overlapping, no text, no labels,
no numbers, no grid lines, no frames.

Each cell shows him fighting, facing to the left, seen in profile from slightly above, in the
same pose and size as the figure in the same place in the second image: the first five figures
swing a weapon from low to high, and the last two hold their arms out straight to shoot a bow.
Follow the second image's poses, not the first's: the first image only shows what he looks like.

His hands are empty: no sword, no dagger, no mace, no bow, no arrow, no weapon of any kind.
Where a hand would hold a weapon, it is a closed fist gripping nothing. Feet planted at the same
height in every cell, with a small soft shadow under them, on a plain white background.
```

**Phillip fighting north** (sheet frames 48–54). Upload `art/painted/brothers/phillip-north.png`, then `art/seeds/brothers/phillip-fight-north.png`. Save it in Downloads as `phillip-fight-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with brown hair, a blue tunic with a red
sash at the waist, grey trousers and tall blue boots, with the same face, hair and clothes, and
in exactly the same painted style, size and lighting as the first image. Arrange it exactly as
the second image: four figures on the top row and three on the bottom row, with the last place
on the bottom row left blank white, each figure whole and separate in its own cell, with wide
white gaps between them and round the edge, nothing touching or overlapping, no text, no labels,
no numbers, no grid lines, no frames.

Each cell shows him fighting, facing away from the viewer, seen from behind and slightly above,
his face hidden, only the back of his head and hair showing, in the same pose and size as the
figure in the same place in the second image: the first five figures swing a weapon from low to
high, and the last two hold their arms out straight to shoot a bow. Follow the second image's
poses, not the first's: the first image only shows what he looks like.

His hands are empty: no sword, no dagger, no mace, no bow, no arrow, no weapon of any kind.
Where a hand would hold a weapon, it is a closed fist gripping nothing. Feet planted at the same
height in every cell, with a small soft shadow under them, on a plain white background.
```

**Phillip fighting east** (sheet frames 56–62). Upload `art/painted/brothers/phillip-east.png`, then `art/seeds/brothers/phillip-fight-east.png`. Save it in Downloads as `phillip-fight-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with brown hair, a blue tunic with a red
sash at the waist, grey trousers and tall blue boots, with the same face, hair and clothes, and
in exactly the same painted style, size and lighting as the first image. Arrange it exactly as
the second image: four figures on the top row and three on the bottom row, with the last place
on the bottom row left blank white, each figure whole and separate in its own cell, with wide
white gaps between them and round the edge, nothing touching or overlapping, no text, no labels,
no numbers, no grid lines, no frames.

Each cell shows him fighting, facing to the right, seen in profile from slightly above, in the
same pose and size as the figure in the same place in the second image: the first five figures
swing a weapon from low to high, and the last two hold their arms out straight to shoot a bow.
Follow the second image's poses, not the first's: the first image only shows what he looks like.

His hands are empty: no sword, no dagger, no mace, no bow, no arrow, no weapon of any kind.
Where a hand would hold a weapon, it is a closed fist gripping nothing. Feet planted at the same
height in every cell, with a small soft shadow under them, on a plain white background.
```

### Kevin walking

**Kevin walking south** (sheet frames 0–7). Upload `art/painted/brothers/julian-south.png`, then `art/seeds/brothers/kevin-south.png`. Save it in Downloads as `kevin-south.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a slim young man with fair
blond hair, a yellow tunic, grey trousers and yellow boots.

Paint a new sheet of that character, a slim young man with fair blond hair, a yellow tunic, grey
trousers and yellow boots, in exactly the same painted style, size and lighting as the first
image, with the colours of the second image. Arrange it exactly as the second image: four across
and two down, each figure whole and separate in its own cell, with wide white gaps between them
and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no grid
lines, no frames.

Each cell shows him walking toward the viewer, seen from the front and slightly above, in the
same pose and size as the figure in the same place in the second image, so the eight cells form
one smooth walk cycle. Follow the second image's poses and colours, not the first image's
character: the first image only shows the style. Feet at the same height in every cell, with a
small soft shadow under them, on a plain white background.
```

**Kevin walking west** (sheet frames 8–15). Upload `art/painted/brothers/kevin-south.png`, then `art/seeds/brothers/kevin-west.png`. Save it in Downloads as `kevin-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a slim young man with fair blond hair, a yellow tunic,
grey trousers and yellow boots, with the same face, hair and clothes, and in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four across and two down, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Each cell shows him walking to the left, seen in profile from slightly above, in the same pose
and size as the figure in the same place in the second image, so the eight cells form one smooth
walk cycle. Follow the second image's poses, not the first's: the first image only shows what he
looks like. Feet at the same height in every cell, with a small soft shadow under them, on a
plain white background.
```

**Kevin walking north** (sheet frames 16–23). Upload `art/painted/brothers/kevin-south.png`, then `art/seeds/brothers/kevin-north.png`. Save it in Downloads as `kevin-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a slim young man with fair blond hair, a yellow tunic,
grey trousers and yellow boots, with the same face, hair and clothes, and in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four across and two down, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Each cell shows him walking away from the viewer, seen from behind and slightly above, his face
hidden, only the back of his head and hair showing, in the same pose and size as the figure in
the same place in the second image, so the eight cells form one smooth walk cycle. Follow the
second image's poses, not the first's: the first image only shows what he looks like. Feet at
the same height in every cell, with a small soft shadow under them, on a plain white background.
```

**Kevin walking east** (sheet frames 24–31). Upload `art/painted/brothers/kevin-south.png`, then `art/seeds/brothers/kevin-east.png`. Save it in Downloads as `kevin-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a slim young man with fair blond hair, a yellow tunic,
grey trousers and yellow boots, with the same face, hair and clothes, and in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four across and two down, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Each cell shows him walking to the right, seen in profile from slightly above, in the same pose
and size as the figure in the same place in the second image, so the eight cells form one smooth
walk cycle. Follow the second image's poses, not the first's: the first image only shows what he
looks like. Feet at the same height in every cell, with a small soft shadow under them, on a
plain white background.
```

### Kevin fighting

**Kevin fighting south** (sheet frames 32–38). Upload `art/painted/brothers/kevin-south.png`, then `art/seeds/brothers/kevin-fight-south.png`. Save it in Downloads as `kevin-fight-south.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a slim young man with fair blond hair, a yellow tunic,
grey trousers and yellow boots, with the same face, hair and clothes, and in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four figures on the top row and three on the bottom row, with the last place on the bottom row
left blank white, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows him fighting, facing the viewer, seen from the front and slightly above, in the
same pose and size as the figure in the same place in the second image: the first five figures
swing a weapon from low to high, and the last two hold their arms out straight to shoot a bow.
Follow the second image's poses, not the first's: the first image only shows what he looks like.

His hands are empty: no sword, no dagger, no mace, no bow, no arrow, no weapon of any kind.
Where a hand would hold a weapon, it is a closed fist gripping nothing. Feet planted at the same
height in every cell, with a small soft shadow under them, on a plain white background.
```

**Kevin fighting west** (sheet frames 40–46). Upload `art/painted/brothers/kevin-west.png`, then `art/seeds/brothers/kevin-fight-west.png`. Save it in Downloads as `kevin-fight-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a slim young man with fair blond hair, a yellow tunic,
grey trousers and yellow boots, with the same face, hair and clothes, and in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four figures on the top row and three on the bottom row, with the last place on the bottom row
left blank white, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows him fighting, facing to the left, seen in profile from slightly above, in the
same pose and size as the figure in the same place in the second image: the first five figures
swing a weapon from low to high, and the last two hold their arms out straight to shoot a bow.
Follow the second image's poses, not the first's: the first image only shows what he looks like.

His hands are empty: no sword, no dagger, no mace, no bow, no arrow, no weapon of any kind.
Where a hand would hold a weapon, it is a closed fist gripping nothing. Feet planted at the same
height in every cell, with a small soft shadow under them, on a plain white background.
```

**Kevin fighting north** (sheet frames 48–54). Upload `art/painted/brothers/kevin-north.png`, then `art/seeds/brothers/kevin-fight-north.png`. Save it in Downloads as `kevin-fight-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a slim young man with fair blond hair, a yellow tunic,
grey trousers and yellow boots, with the same face, hair and clothes, and in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four figures on the top row and three on the bottom row, with the last place on the bottom row
left blank white, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows him fighting, facing away from the viewer, seen from behind and slightly above,
his face hidden, only the back of his head and hair showing, in the same pose and size as the
figure in the same place in the second image: the first five figures swing a weapon from low to
high, and the last two hold their arms out straight to shoot a bow. Follow the second image's
poses, not the first's: the first image only shows what he looks like.

His hands are empty: no sword, no dagger, no mace, no bow, no arrow, no weapon of any kind.
Where a hand would hold a weapon, it is a closed fist gripping nothing. Feet planted at the same
height in every cell, with a small soft shadow under them, on a plain white background.
```

**Kevin fighting east** (sheet frames 56–62). Upload `art/painted/brothers/kevin-east.png`, then `art/seeds/brothers/kevin-fight-east.png`. Save it in Downloads as `kevin-fight-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a slim young man with fair blond hair, a yellow tunic,
grey trousers and yellow boots, with the same face, hair and clothes, and in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four figures on the top row and three on the bottom row, with the last place on the bottom row
left blank white, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows him fighting, facing to the right, seen in profile from slightly above, in the
same pose and size as the figure in the same place in the second image: the first five figures
swing a weapon from low to high, and the last two hold their arms out straight to shoot a bow.
Follow the second image's poses, not the first's: the first image only shows what he looks like.

His hands are empty: no sword, no dagger, no mace, no bow, no arrow, no weapon of any kind.
Where a hand would hold a weapon, it is a closed fist gripping nothing. Feet planted at the same
height in every cell, with a small soft shadow under them, on a plain white background.
```

### Falling, dying and sleeping

`<name>-falling.png` holds the brother's one-off poses: falling, dying, sinking, standing still and
sleeping. Their prompts are under "The brothers falling, dying and sleeping" further down; they are
best painted once the walking and fighting are done.

## Weapons

The game draws a brother's weapon separately from the brother, from the objects sheet
(`assets/shape_3_Objects_16x16_x116.png`), turned to one of 8 or 16 angles and moved with his
hand frame by frame. Each weapon prompt needs only its seed.

In the 16-angle sheets, the first eight cells show the weapon side-on, turning in steps. The last
eight are the same angles seen end-on, pointing toward or away from the viewer, so they look much
shorter. That is deliberate and has to stay.

**Dirk** (objects frames 64–79, 16 cells). Upload `art/seeds/weapons/dirk.png`. Save it in Downloads as `dirk.png`.

```text
A sheet of 16 painted game items on a plain white background, arranged exactly as in the
reference image: four across and four down, each item whole and separate in its own cell, with
wide white gaps between them and round the edge, nothing touching or overlapping, no text, no
labels, no numbers, no grid lines, no frames, no hands, no shadows, no table, no wall, no rack.

Every cell shows the same object: a short dagger with a plain steel blade, a small crossguard
and a brown leather grip. In each cell it lies at exactly the same angle, length and position in
its cell as the item in the same place in the reference image, so the cells show one object at
different angles. Where the reference item looks short, it is pointing toward or away from the
viewer: paint it foreshortened, not smaller.

Crisp clean outlines, soft cel shading, lit from the upper left, colours close to the
reference's. Detailed, but clear when shown small.
```

**Mace** (objects frames 32–47, 16 cells). Upload `art/seeds/weapons/mace.png`. Save it in Downloads as `mace.png`.

```text
A sheet of 16 painted game items on a plain white background, arranged exactly as in the
reference image: four across and four down, each item whole and separate in its own cell, with
wide white gaps between them and round the edge, nothing touching or overlapping, no text, no
labels, no numbers, no grid lines, no frames, no hands, no shadows, no table, no wall, no rack.

Every cell shows the same object: a mace with a wooden handle and a round iron head. In each
cell it lies at exactly the same angle, length and position in its cell as the item in the same
place in the reference image, so the cells show one object at different angles. Where the
reference item looks short, it is pointing toward or away from the viewer: paint it
foreshortened, not smaller.

Crisp clean outlines, soft cel shading, lit from the upper left, colours close to the
reference's. Detailed, but clear when shown small.
```

**Sword** (objects frames 48–63, 16 cells). Upload `art/seeds/weapons/sword.png`. Save it in Downloads as `sword.png`.

```text
A sheet of 16 painted game items on a plain white background, arranged exactly as in the
reference image: four across and four down, each item whole and separate in its own cell, with
wide white gaps between them and round the edge, nothing touching or overlapping, no text, no
labels, no numbers, no grid lines, no frames, no hands, no shadows, no table, no wall, no rack.

Every cell shows the same object: a straight steel sword with a crossguard and a brown leather
grip. In each cell it lies at exactly the same angle, length and position in its cell as the
item in the same place in the reference image, so the cells show one object at different angles.
Where the reference item looks short, it is pointing toward or away from the viewer: paint it
foreshortened, not smaller.

Crisp clean outlines, soft cel shading, lit from the upper left, colours close to the
reference's. Detailed, but clear when shown small.
```

**Bow** (objects frames 80–87, 8 cells). Upload `art/seeds/weapons/bow.png`. Save it in Downloads as `bow.png`.

```text
A sheet of 8 painted game items on a plain white background, arranged exactly as in the
reference image: four across and two down, each item whole and separate in its own cell, with
wide white gaps between them and round the edge, nothing touching or overlapping, no text, no
labels, no numbers, no grid lines, no frames, no hands, no shadows, no table, no wall, no rack.

Every cell shows the same object: a curved wooden longbow with a taut string. In each cell it
lies at exactly the same angle, length and position in its cell as the item in the same place in
the reference image, so the cells show one object at different angles. Where the reference item
looks short, it is pointing toward or away from the viewer: paint it foreshortened, not smaller.
The cells on the top row show the bow at rest; the cells on the bottom row show it fully drawn,
so its curve is deeper.

Crisp clean outlines, soft cel shading, lit from the upper left, colours close to the
reference's. Detailed, but clear when shown small.
```

**Wand** (objects frames 103–110, 8 cells). Upload `art/seeds/weapons/wand.png`. Save it in Downloads as `wand.png`.

```text
A sheet of 8 painted game items on a plain white background, arranged exactly as in the
reference image: four across and two down, each item whole and separate in its own cell, with
wide white gaps between them and round the edge, nothing touching or overlapping, no text, no
labels, no numbers, no grid lines, no frames, no hands, no shadows, no table, no wall, no rack.

Every cell shows the same object: a slim black magic wand with a glowing red and yellow tip. In
each cell it lies at exactly the same angle, length and position in its cell as the item in the
same place in the reference image, so the cells show one object at different angles. Where the
reference item looks short, it is pointing toward or away from the viewer: paint it
foreshortened, not smaller.

Crisp clean outlines, soft cel shading, lit from the upper left, colours close to the
reference's. Detailed, but clear when shown small.
```

**Arrows** (objects frames 0–7, 8 cells). Upload `art/seeds/weapons/arrows.png`. Save it in Downloads as `arrows.png`.

```text
A sheet of 8 painted game items on a plain white background, arranged exactly as in the
reference image: four across and two down, each item whole and separate in its own cell, with
wide white gaps between them and round the edge, nothing touching or overlapping, no text, no
labels, no numbers, no grid lines, no frames, no hands, no shadows, no table, no wall, no rack.

Every cell shows the same object: a wooden arrow with a red head and pale fletching, in flight.
In each cell it lies at exactly the same angle, length and position in its cell as the item in
the same place in the reference image, so the cells show one object at different angles. Where
the reference item looks short, it is pointing toward or away from the viewer: paint it
foreshortened, not smaller. The red end in the reference is the arrowhead: keep it at the same
end.

Crisp clean outlines, soft cel shading, lit from the upper left, colours close to the
reference's. Detailed, but clear when shown small.
```

**Magic bolts** (objects frames 89–96, 8 cells). Upload `art/seeds/weapons/bolts.png`. Save it in Downloads as `bolts.png`.

```text
A sheet of 8 painted game items on a plain white background, arranged exactly as in the
reference image: four across and two down, each item whole and separate in its own cell, with
wide white gaps between them and round the edge, nothing touching or overlapping, no text, no
labels, no numbers, no grid lines, no frames, no hands, no shadows, no table, no wall, no rack.

Every cell shows the same object: a streak of blue magical fire, bright white at its core,
flying point first. In each cell it lies at exactly the same angle, length and position in its
cell as the item in the same place in the reference image, so the cells show one object at
different angles. Where the reference item looks short, it is pointing toward or away from the
viewer: paint it foreshortened, not smaller. The narrow tail in the reference trails behind the
bolt: keep it at the same end.

Crisp clean outlines, soft cel shading, lit from the upper left, colours close to the
reference's. Detailed, but clear when shown small.
```

### Before painted weapons can be used

- **The grip has to stay where the original had it.** The game places each weapon frame by its
  corner, so the brother's hand lines up with the original grip. The packing tool lines frames up
  by the feet, which suits people but not weapons: it needs a mode that lines each painted item up
  with the original's outline instead.
- **The walking bow is different.** While a brother walks with the bow, the game shows it slung,
  using objects frames 30, 81 and 83, not the shooting frames.
- **The magic bolt's burst** (frame 88) has its own seed, `weapons/bolt-burst.png`; its prompt
  is under "The magic bolt's burst" further down.

## Everything else

Every other sprite has seed sheets in `art/seeds/`, and every seed has a complete prompt below.
Most prompts take more than one image: a finished sheet for what a character looks like, then the
seed. Where a character has no finished sheet yet, Julian's painted south walk
(`art/painted/brothers/julian-south.png`) is given first, for the painting style only, so that
everything matches the brothers.

**Order:** within each character, paint the sheet marked **first** before the others, since the
others use it as their reference. Keep each finished sheet in `art/painted/`, in the folder of the
same name as its seed's.

### The brothers falling, dying and sleeping

Seeds in `art/seeds/brothers/`, from frames 39, 47, 55, 63 and 64–66 of each brother's sheet. Paint
these after that brother's walking sheets.

**Julian falling.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/brothers/julian-falling.png`. Save it in Downloads as `julian-falling.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with black shoulder-length hair, a long-
sleeved red tunic, a wide dark leather belt, grey trousers and tan leather boots, with the same
face, hair and clothes, in exactly the same painted style, size and lighting as the first image.
Arrange it exactly as the second image: four on the top row and three on the bottom row, with
the last place on the bottom row left blank white, each figure whole and separate in its own
cell, with wide white gaps between them and round the edge, nothing touching or overlapping, no
text, no labels, no numbers, no grid lines, no frames.

Cell by cell, left to right along the top row and then the bottom row: 1, staggering backwards,
hit; 2, falling over backwards; 3, sinking, with only his head, shoulders and raised arms
showing, as in the reference; 4, collapsing, struck; 5, standing still facing the viewer, hands
on hips; 6, standing still facing the viewer, hands on hips; 7, lying asleep on the ground, as
in the reference. Each figure is in the same pose and size as the figure in the same place in
the second image. Follow the second image's poses, not the first's: the first image only shows
what he looks like. His hands are empty: no weapon of any kind.

Each figure has a small soft shadow under it, as in the second image, on a plain white
background.
```

**Phillip falling.** Upload `art/painted/brothers/phillip-south.png`, then `art/seeds/brothers/phillip-falling.png`. Save it in Downloads as `phillip-falling.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a young man with brown hair, a blue tunic with a red
sash at the waist, grey trousers and tall blue boots, with the same face, hair and clothes, in
exactly the same painted style, size and lighting as the first image. Arrange it exactly as the
second image: four on the top row and three on the bottom row, with the last place on the bottom
row left blank white, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Cell by cell, left to right along the top row and then the bottom row: 1, staggering backwards,
hit; 2, falling over backwards; 3, sinking, with only his head, shoulders and raised arms
showing, as in the reference; 4, collapsing, struck; 5, standing still facing the viewer, hands
on hips; 6, standing still facing the viewer, hands on hips; 7, lying asleep on the ground, as
in the reference. Each figure is in the same pose and size as the figure in the same place in
the second image. Follow the second image's poses, not the first's: the first image only shows
what he looks like. His hands are empty: no weapon of any kind.

Each figure has a small soft shadow under it, as in the second image, on a plain white
background.
```

**Kevin falling.** Upload `art/painted/brothers/kevin-south.png`, then `art/seeds/brothers/kevin-falling.png`. Save it in Downloads as `kevin-falling.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same young man, a slim young man with fair blond hair, a yellow tunic,
grey trousers and yellow boots, with the same face, hair and clothes, in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four on the top row and three on the bottom row, with the last place on the bottom row left
blank white, each figure whole and separate in its own cell, with wide white gaps between them
and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no grid
lines, no frames.

Cell by cell, left to right along the top row and then the bottom row: 1, staggering backwards,
hit; 2, falling over backwards; 3, sinking, with only his head, shoulders and raised arms
showing, as in the reference; 4, collapsing, struck; 5, standing still facing the viewer, hands
on hips; 6, standing still facing the viewer, hands on hips; 7, lying asleep on the ground, as
in the reference. Each figure is in the same pose and size as the figure in the same place in
the second image. Follow the second image's poses, not the first's: the first image only shows
what he looks like. His hands are empty: no weapon of any kind.

Each figure has a small soft shadow under it, as in the second image, on a plain white
background.
```

### The magic bolt's burst

Seed in `art/seeds/weapons/`, from objects frame 88.

**Bolt burst.** Upload `art/seeds/weapons/bolt-burst.png`. Save it in Downloads as `bolt-burst.png`.

```text
A single painted game effect on a plain white background, in the middle of the image, the same
size and place as in the reference image, with no text, no labels, no frames and no shadow: a
burst of blue magical fire, a ragged ball of blue flame with a bright white centre and sparks
flying out, the same shape and colours as the reference. Crisp clean outlines, soft cel shading,
lit from the upper left, rich colours close to the seed's. Detailed, but clear when shown small.
```

### Objects

Seeds in `art/seeds/objects/`, from the objects sheet (`shape_3_Objects`, 16×16): the things lying
on the ground or carried, such as keys, food, gold, chests, potions, a scroll, gems and a skull.
Many frames hold **two small items**, one in the top half of the cell and one in the bottom half:
the game shows each half on its own, so they have to stay apart. Frames 97 and 98 are empty and
have no seed.

**Painted with Draw Things instead.** Objects don't animate, so they can be painted one at a time
on this Mac, with no sheet to upload. `utility/sprites/items.txt` lists the 42 objects lying
about the world: each one's frame, which half of it, and what it is (from `inv_list` and
`obytes` in the game's source). With Draw Things open, its API server on (HTTP, port 7860), Qwen
Image Edit 2511 chosen and the Image Edit 2511 Lightning LoRA added, run from the repo root:

    sh utility/sprites/paintitems.sh

It makes a seed of each object alone in `art/seeds/objects/single/` and paints it into
`art/painted/objects/raw/<object>-1987.png`, about two to three minutes each, skipping any already
done; `sh utility/sprites/paintitems.sh 2024 herb` paints one object again with another seed.
Then `sh utility/sprites/packitems.sh` cuts each painting out, fits it where the original object
sits, adds a soft shadow and writes the strips in `assets/hires/` that the game draws (F10), with
previews in `art/painted/objects/`. To use another seed's painting for an object, or none, name it
in `art/painted/objects/chosen.txt` (`herb 2024`, or `herb -`). Frame 30 is the bow carried while walking, so it is left alone.
The prompts below still work for ChatGPT if a whole sheet is wanted.

**Objects 8–15.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/objects/items-08-15.png`. Save it in Downloads as `items-08-15.png`.

```text
The first image is a finished sheet of a character: use it only for the painting style. The
second image is a seed sheet of small items from a medieval fantasy adventure game.

Paint a new sheet of the same items in exactly the same painted style and lighting as the first
image. Arrange it exactly as the second image: four across and two down, each cell whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames. Every item is painted
as a detailed version of exactly the object shown in the same place in the second image: the
same object, shape, colours, size and position in its cell. Where a cell holds two small items,
one above the other, keep them as two separate items, each in its own half of the cell, not
touching. No hands, no table, no scenery.

A small soft shadow only where the second image has one, on a plain white background. Crisp
clean outlines, soft cel shading, lit from the upper left, rich colours close to the seed's.
Detailed, but clear when shown small.
```

**Objects 16–23.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/objects/items-16-23.png`. Save it in Downloads as `items-16-23.png`.

```text
The first image is a finished sheet of a character: use it only for the painting style. The
second image is a seed sheet of small items from a medieval fantasy adventure game.

Paint a new sheet of the same items in exactly the same painted style and lighting as the first
image. Arrange it exactly as the second image: four across and two down, each cell whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames. Every item is painted
as a detailed version of exactly the object shown in the same place in the second image: the
same object, shape, colours, size and position in its cell. Where a cell holds two small items,
one above the other, keep them as two separate items, each in its own half of the cell, not
touching. No hands, no table, no scenery.

A small soft shadow only where the second image has one, on a plain white background. Crisp
clean outlines, soft cel shading, lit from the upper left, rich colours close to the seed's.
Detailed, but clear when shown small.
```

**Objects 24–31.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/objects/items-24-31.png`. Save it in Downloads as `items-24-31.png`.

```text
The first image is a finished sheet of a character: use it only for the painting style. The
second image is a seed sheet of small items from a medieval fantasy adventure game.

Paint a new sheet of the same items in exactly the same painted style and lighting as the first
image. Arrange it exactly as the second image: four across and two down, each cell whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames. Every item is painted
as a detailed version of exactly the object shown in the same place in the second image: the
same object, shape, colours, size and position in its cell. Where a cell holds two small items,
one above the other, keep them as two separate items, each in its own half of the cell, not
touching. No hands, no table, no scenery.

A small soft shadow only where the second image has one, on a plain white background. Crisp
clean outlines, soft cel shading, lit from the upper left, rich colours close to the seed's.
Detailed, but clear when shown small.
```

**Objects 99–102.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/objects/items-99-102.png`. Save it in Downloads as `items-99-102.png`.

```text
The first image is a finished sheet of a character: use it only for the painting style. The
second image is a seed sheet of small items from a medieval fantasy adventure game.

Paint a new sheet of the same items in exactly the same painted style and lighting as the first
image. Arrange it exactly as the second image: four in one row, each cell whole and separate in
its own cell, with wide white gaps between them and round the edge, nothing touching or
overlapping, no text, no labels, no numbers, no grid lines, no frames. Every item is painted as
a detailed version of exactly the object shown in the same place in the second image: the same
object, shape, colours, size and position in its cell. Where a cell holds two small items, one
above the other, keep them as two separate items, each in its own half of the cell, not
touching. No hands, no table, no scenery.

A small soft shadow only where the second image has one, on a plain white background. Crisp
clean outlines, soft cel shading, lit from the upper left, rich colours close to the seed's.
Detailed, but clear when shown small.
```

**Objects 111–115.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/objects/items-111-115.png`. Save it in Downloads as `items-111-115.png`.

```text
The first image is a finished sheet of a character: use it only for the painting style. The
second image is a seed sheet of small items from a medieval fantasy adventure game.

Paint a new sheet of the same items in exactly the same painted style and lighting as the first
image. Arrange it exactly as the second image: four on the top row and one on the bottom row,
with the last three places on the bottom row left blank white, each cell whole and separate in
its own cell, with wide white gaps between them and round the edge, nothing touching or
overlapping, no text, no labels, no numbers, no grid lines, no frames. Every item is painted as
a detailed version of exactly the object shown in the same place in the second image: the same
object, shape, colours, size and position in its cell. Where a cell holds two small items, one
above the other, keep them as two separate items, each in its own half of the cell, not
touching. No hands, no table, no scenery.

A small soft shadow only where the second image has one, on a plain white background. Crisp
clean outlines, soft cel shading, lit from the upper left, rich colours close to the seed's.
Detailed, but clear when shown small.
```

### Enemies

Seeds in `art/seeds/enemies/`. The enemy sheets share the brothers' layout, but each holds **two
creatures on alternate frames**, so each creature walks with four frames a direction, not eight.
The seeds pick out one creature at a time.

#### Hooded brutes (`shape_6_Ogre`)

**Grey brute walking south (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/ogre-grey-walk-south.png`. Save it in Downloads as `ogre-grey-walk-south.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a hulking hooded brute with
glowing yellow eyes, dark grey padded armour with brown leather straps, heavy fists.

Paint a new sheet of that character in exactly the same painted style and lighting as the first
image, with the sizes and colours of the second image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows it walking toward the viewer, seen from the front and slightly above, so the
four cells form one smooth walk cycle. Each figure is in the same pose and size as the figure in
the same place in the second image. Follow the second image's poses and colours, not the first
image's character: the first image only shows the style.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background. Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close
to the seed's. Detailed, but clear when shown small.
```

**Grey brute walking west.** Upload `art/painted/enemies/ogre-grey-walk-south.png`, then `art/seeds/enemies/ogre-grey-walk-west.png`. Save it in Downloads as `ogre-grey-walk-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, dark
grey padded armour with brown leather straps, heavy fists, looking exactly the same, in exactly
the same painted style, size and lighting as the first image. Arrange it exactly as the second
image: four in one row, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Each cell shows it walking to the left, seen in profile from slightly above, so the four cells
form one smooth walk cycle. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Grey brute walking north.** Upload `art/painted/enemies/ogre-grey-walk-south.png`, then `art/seeds/enemies/ogre-grey-walk-north.png`. Save it in Downloads as `ogre-grey-walk-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, dark
grey padded armour with brown leather straps, heavy fists, looking exactly the same, in exactly
the same painted style, size and lighting as the first image. Arrange it exactly as the second
image: four in one row, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Each cell shows it walking away from the viewer, seen from behind and slightly above, so the
four cells form one smooth walk cycle. Each figure is in the same pose and size as the figure in
the same place in the second image. Follow the second image's poses, not the first's: the first
image only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Grey brute walking east.** Upload `art/painted/enemies/ogre-grey-walk-south.png`, then `art/seeds/enemies/ogre-grey-walk-east.png`. Save it in Downloads as `ogre-grey-walk-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, dark
grey padded armour with brown leather straps, heavy fists, looking exactly the same, in exactly
the same painted style, size and lighting as the first image. Arrange it exactly as the second
image: four in one row, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Each cell shows it walking to the right, seen in profile from slightly above, so the four cells
form one smooth walk cycle. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Grey brute fighting south.** Upload `art/painted/enemies/ogre-grey-walk-south.png`, then `art/seeds/enemies/ogre-grey-fight-south.png`. Save it in Downloads as `ogre-grey-fight-south.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, dark
grey padded armour with brown leather straps, heavy fists, looking exactly the same, in exactly
the same painted style, size and lighting as the first image. Arrange it exactly as the second
image: four in one row, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Every cell shows it facing the viewer, seen from slightly above. In the first three cells it
swings its heavy fists; in the fourth it is crouching low, hunched over. Each figure is in the
same pose and size as the figure in the same place in the second image. Follow the second
image's poses, not the first's: the first image only shows what it looks like. Its hands are
empty: no weapon of any kind.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Grey brute fighting west.** Upload `art/painted/enemies/ogre-grey-walk-south.png`, then `art/seeds/enemies/ogre-grey-fight-west.png`. Save it in Downloads as `ogre-grey-fight-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, dark
grey padded armour with brown leather straps, heavy fists, looking exactly the same, in exactly
the same painted style, size and lighting as the first image. Arrange it exactly as the second
image: four in one row, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Every cell shows it facing to the left, seen from slightly above. In the first three cells it
swings its heavy fists; in the fourth it is thrown backwards, wounded. Each figure is in the
same pose and size as the figure in the same place in the second image. Follow the second
image's poses, not the first's: the first image only shows what it looks like. Its hands are
empty: no weapon of any kind.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Grey brute fighting north.** Upload `art/painted/enemies/ogre-grey-walk-south.png`, then `art/seeds/enemies/ogre-grey-fight-north.png`. Save it in Downloads as `ogre-grey-fight-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, dark
grey padded armour with brown leather straps, heavy fists, looking exactly the same, in exactly
the same painted style, size and lighting as the first image. Arrange it exactly as the second
image: four in one row, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Every cell shows it facing away from the viewer, seen from slightly above. In the first three
cells it swings its heavy fists; in the fourth it is sinking, with only its head, shoulders and
raised arms showing, as in the reference. Each figure is in the same pose and size as the figure
in the same place in the second image. Follow the second image's poses, not the first's: the
first image only shows what it looks like. Its hands are empty: no weapon of any kind.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Grey brute fighting east.** Upload `art/painted/enemies/ogre-grey-walk-south.png`, then `art/seeds/enemies/ogre-grey-fight-east.png`. Save it in Downloads as `ogre-grey-fight-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, dark
grey padded armour with brown leather straps, heavy fists, looking exactly the same, in exactly
the same painted style, size and lighting as the first image. Arrange it exactly as the second
image: four in one row, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Every cell shows it facing to the right, seen from slightly above. In the first three cells it
swings its heavy fists; in the fourth it is collapsing, wounded. Each figure is in the same pose
and size as the figure in the same place in the second image. Follow the second image's poses,
not the first's: the first image only shows what it looks like. Its hands are empty: no weapon
of any kind.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Brown brute walking south (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/ogre-brown-walk-south.png`. Save it in Downloads as `ogre-brown-walk-south.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a hulking hooded brute with
glowing yellow eyes, brown leather armour over dark grey cloth, heavy fists.

Paint a new sheet of that character in exactly the same painted style and lighting as the first
image, with the sizes and colours of the second image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows it walking toward the viewer, seen from the front and slightly above, so the
four cells form one smooth walk cycle. Each figure is in the same pose and size as the figure in
the same place in the second image. Follow the second image's poses and colours, not the first
image's character: the first image only shows the style.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background. Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close
to the seed's. Detailed, but clear when shown small.
```

**Brown brute walking west.** Upload `art/painted/enemies/ogre-brown-walk-south.png`, then `art/seeds/enemies/ogre-brown-walk-west.png`. Save it in Downloads as `ogre-brown-walk-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, brown
leather armour over dark grey cloth, heavy fists, looking exactly the same, in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows it walking to the left, seen in profile from slightly above, so the four cells
form one smooth walk cycle. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Brown brute walking north.** Upload `art/painted/enemies/ogre-brown-walk-south.png`, then `art/seeds/enemies/ogre-brown-walk-north.png`. Save it in Downloads as `ogre-brown-walk-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, brown
leather armour over dark grey cloth, heavy fists, looking exactly the same, in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows it walking away from the viewer, seen from behind and slightly above, so the
four cells form one smooth walk cycle. Each figure is in the same pose and size as the figure in
the same place in the second image. Follow the second image's poses, not the first's: the first
image only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Brown brute walking east.** Upload `art/painted/enemies/ogre-brown-walk-south.png`, then `art/seeds/enemies/ogre-brown-walk-east.png`. Save it in Downloads as `ogre-brown-walk-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, brown
leather armour over dark grey cloth, heavy fists, looking exactly the same, in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows it walking to the right, seen in profile from slightly above, so the four cells
form one smooth walk cycle. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Brown brute fighting south.** Upload `art/painted/enemies/ogre-brown-walk-south.png`, then `art/seeds/enemies/ogre-brown-fight-south.png`. Save it in Downloads as `ogre-brown-fight-south.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, brown
leather armour over dark grey cloth, heavy fists, looking exactly the same, in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Every cell shows it facing the viewer, seen from slightly above. In the first three cells it
swings its heavy fists; in the fourth it is crouching low, hunched over. Each figure is in the
same pose and size as the figure in the same place in the second image. Follow the second
image's poses, not the first's: the first image only shows what it looks like. Its hands are
empty: no weapon of any kind.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Brown brute fighting west.** Upload `art/painted/enemies/ogre-brown-walk-south.png`, then `art/seeds/enemies/ogre-brown-fight-west.png`. Save it in Downloads as `ogre-brown-fight-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, brown
leather armour over dark grey cloth, heavy fists, looking exactly the same, in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Every cell shows it facing to the left, seen from slightly above. In the first three cells it
swings its heavy fists; in the fourth it is thrown backwards, wounded. Each figure is in the
same pose and size as the figure in the same place in the second image. Follow the second
image's poses, not the first's: the first image only shows what it looks like. Its hands are
empty: no weapon of any kind.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Brown brute fighting north.** Upload `art/painted/enemies/ogre-brown-walk-south.png`, then `art/seeds/enemies/ogre-brown-fight-north.png`. Save it in Downloads as `ogre-brown-fight-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, brown
leather armour over dark grey cloth, heavy fists, looking exactly the same, in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Every cell shows it facing away from the viewer, seen from slightly above. In the first three
cells it swings its heavy fists; in the fourth it is sinking, with only its head, shoulders and
raised arms showing, as in the reference. Each figure is in the same pose and size as the figure
in the same place in the second image. Follow the second image's poses, not the first's: the
first image only shows what it looks like. Its hands are empty: no weapon of any kind.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Brown brute fighting east.** Upload `art/painted/enemies/ogre-brown-walk-south.png`, then `art/seeds/enemies/ogre-brown-fight-east.png`. Save it in Downloads as `ogre-brown-fight-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, brown
leather armour over dark grey cloth, heavy fists, looking exactly the same, in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Every cell shows it facing to the right, seen from slightly above. In the first three cells it
swings its heavy fists; in the fourth it is collapsing, wounded. Each figure is in the same pose
and size as the figure in the same place in the second image. Follow the second image's poses,
not the first's: the first image only shows what it looks like. Its hands are empty: no weapon
of any kind.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

#### Wraith and skeleton (`shape_7_Ghost`)

**Wraith gliding south (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/wraith-walk-south.png`. Save it in Downloads as `wraith-walk-south.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a tall wraith in a flowing
black hooded robe, its face hidden except two glowing white eyes.

Paint a new sheet of that character in exactly the same painted style and lighting as the first
image, with the sizes and colours of the second image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows it gliding toward the viewer, seen from the front and slightly above, so the
four cells form one smooth movement cycle. Each figure is in the same pose and size as the
figure in the same place in the second image. Follow the second image's poses and colours, not
the first image's character: the first image only shows the style.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background. Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close
to the seed's. Detailed, but clear when shown small.
```

**Wraith gliding west.** Upload `art/painted/enemies/wraith-walk-south.png`, then `art/seeds/enemies/wraith-walk-west.png`. Save it in Downloads as `wraith-walk-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a tall wraith in a flowing black hooded robe, its face
hidden except two glowing white eyes, looking exactly the same, in exactly the same painted
style, size and lighting as the first image. Arrange it exactly as the second image: four in one
row, each figure whole and separate in its own cell, with wide white gaps between them and round
the edge, nothing touching or overlapping, no text, no labels, no numbers, no grid lines, no
frames.

Each cell shows it gliding to the left, seen in profile from slightly above, so the four cells
form one smooth movement cycle. Each figure is in the same pose and size as the figure in the
same place in the second image. Follow the second image's poses, not the first's: the first
image only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Wraith gliding north.** Upload `art/painted/enemies/wraith-walk-south.png`, then `art/seeds/enemies/wraith-walk-north.png`. Save it in Downloads as `wraith-walk-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a tall wraith in a flowing black hooded robe, its face
hidden except two glowing white eyes, looking exactly the same, in exactly the same painted
style, size and lighting as the first image. Arrange it exactly as the second image: four in one
row, each figure whole and separate in its own cell, with wide white gaps between them and round
the edge, nothing touching or overlapping, no text, no labels, no numbers, no grid lines, no
frames.

Each cell shows it gliding away from the viewer, seen from behind and slightly above, so the
four cells form one smooth movement cycle. Each figure is in the same pose and size as the
figure in the same place in the second image. Follow the second image's poses, not the first's:
the first image only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Wraith gliding east.** Upload `art/painted/enemies/wraith-walk-south.png`, then `art/seeds/enemies/wraith-walk-east.png`. Save it in Downloads as `wraith-walk-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a tall wraith in a flowing black hooded robe, its face
hidden except two glowing white eyes, looking exactly the same, in exactly the same painted
style, size and lighting as the first image. Arrange it exactly as the second image: four in one
row, each figure whole and separate in its own cell, with wide white gaps between them and round
the edge, nothing touching or overlapping, no text, no labels, no numbers, no grid lines, no
frames.

Each cell shows it gliding to the right, seen in profile from slightly above, so the four cells
form one smooth movement cycle. Each figure is in the same pose and size as the figure in the
same place in the second image. Follow the second image's poses, not the first's: the first
image only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Skeleton walking south (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/skeleton-walk-south.png`. Save it in Downloads as `skeleton-walk-south.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a skeleton warrior of pale
bones with hollow eye sockets.

Paint a new sheet of that character in exactly the same painted style and lighting as the first
image, with the sizes and colours of the second image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows it walking toward the viewer, seen from the front and slightly above, so the
four cells form one smooth walk cycle. Each figure is in the same pose and size as the figure in
the same place in the second image. Follow the second image's poses and colours, not the first
image's character: the first image only shows the style.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background. Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close
to the seed's. Detailed, but clear when shown small.
```

**Skeleton walking west.** Upload `art/painted/enemies/skeleton-walk-south.png`, then `art/seeds/enemies/skeleton-walk-west.png`. Save it in Downloads as `skeleton-walk-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a skeleton warrior of pale bones with hollow eye
sockets, looking exactly the same, in exactly the same painted style, size and lighting as the
first image. Arrange it exactly as the second image: four in one row, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows it walking to the left, seen in profile from slightly above, so the four cells
form one smooth walk cycle. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Skeleton walking north.** Upload `art/painted/enemies/skeleton-walk-south.png`, then `art/seeds/enemies/skeleton-walk-north.png`. Save it in Downloads as `skeleton-walk-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a skeleton warrior of pale bones with hollow eye
sockets, looking exactly the same, in exactly the same painted style, size and lighting as the
first image. Arrange it exactly as the second image: four in one row, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows it walking away from the viewer, seen from behind and slightly above, so the
four cells form one smooth walk cycle. Each figure is in the same pose and size as the figure in
the same place in the second image. Follow the second image's poses, not the first's: the first
image only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Skeleton walking east.** Upload `art/painted/enemies/skeleton-walk-south.png`, then `art/seeds/enemies/skeleton-walk-east.png`. Save it in Downloads as `skeleton-walk-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a skeleton warrior of pale bones with hollow eye
sockets, looking exactly the same, in exactly the same painted style, size and lighting as the
first image. Arrange it exactly as the second image: four in one row, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows it walking to the right, seen in profile from slightly above, so the four cells
form one smooth walk cycle. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Wraith fighting.** Upload `art/painted/enemies/wraith-walk-south.png`, then `art/seeds/enemies/wraith-fight.png`. Save it in Downloads as `wraith-fight.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a tall wraith in a flowing black hooded robe, its face
hidden except two glowing white eyes, looking exactly the same, in exactly the same painted
style, size and lighting as the first image. Arrange it exactly as the second image: four across
and two down, each figure whole and separate in its own cell, with wide white gaps between them
and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no grid
lines, no frames.

Every cell shows it casting crackling blue lightning from its hands, seen from slightly above.
The top row shows two cells facing the viewer, then two facing to the left; the bottom row shows
two facing away from the viewer, then two facing to the right. Each figure is in the same pose
and size as the figure in the same place in the second image. Follow the second image's poses,
not the first's: the first image only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Skeleton fighting.** Upload `art/painted/enemies/skeleton-walk-south.png`, then `art/seeds/enemies/skeleton-fight.png`. Save it in Downloads as `skeleton-fight.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a skeleton warrior of pale bones with hollow eye
sockets, looking exactly the same, in exactly the same painted style, size and lighting as the
first image. Arrange it exactly as the second image: four across and two down, each figure whole
and separate in its own cell, with wide white gaps between them and round the edge, nothing
touching or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Every cell shows it striking with its bony fists, seen from slightly above. The top row shows
two cells facing the viewer, then two facing to the left; the bottom row shows two facing away
from the viewer, then two facing to the right. Each figure is in the same pose and size as the
figure in the same place in the second image. Follow the second image's poses, not the first's:
the first image only shows what it looks like. Its hands are empty: no weapon of any kind.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Brute on the ghost sheet.** Upload `art/painted/enemies/ogre-brown-walk-south.png`, then `art/seeds/enemies/ghost-sheet-brute-walk.png`. Save it in Downloads as `ghost-sheet-brute-walk.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a hulking hooded brute with glowing yellow eyes, brown
leather armour over dark grey cloth, heavy fists, looking exactly the same, in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four across and two down, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Every cell shows it walking, two steps in each direction, seen from slightly above. The top row
shows two cells facing the viewer, then two facing to the left; the bottom row shows two facing
away from the viewer, then two facing to the right. Each figure is in the same pose and size as
the figure in the same place in the second image. Follow the second image's poses, not the
first's: the first image only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Wraith and skeleton endings.** Upload `art/painted/enemies/wraith-walk-south.png`, then `art/painted/enemies/skeleton-walk-south.png`, then `art/seeds/enemies/wraith-skeleton-endings.png`. Save it in Downloads as `wraith-skeleton-endings.png`.

```text
The first two images show finished sheets of the characters, for what they look like. The last
image is a seed sheet of new poses: the wraith and the skeleton destroyed, and one other figure.
Paint a new sheet of the same characters, looking exactly the same, in exactly the same painted
style and lighting.

Arrange it exactly as the last image: four across and two down, each figure whole and separate
in its own cell, with wide white gaps between them and round the edge, nothing touching or
overlapping, no text, no labels, no numbers, no grid lines, no frames. Cell by cell, left to
right along the top row and then the bottom row: 1, a small heap of black ash where the wraith
was; 2, the skeleton bursting apart into scattered bones; 3, the wraith's black robe breaking up
into scattered dark shreds; 4, the skeleton falling apart; 5, a hulking hooded brute sinking,
with only its head, shoulders and raised arms showing; 6, a small heap of bones and a skull; 7,
dark shreds scattering; 8, the skeleton collapsing in pieces. Each one is in the same pose,
place and size as the one in the same place in the last image, so it still fits the game.

Each figure has a small soft shadow under it, as in the reference. On a plain white background.
Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close to the
seed's. Detailed, but clear when shown small.
```

#### Spider, dark knight and snake (`shape_8_DKnight-Spiders`)

**Spider crawling south (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/spider-walk-south.png`. Save it in Downloads as `spider-walk-south.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a giant black spider with red
markings and eight jointed legs.

Paint a new sheet of that character in exactly the same painted style and lighting as the first
image, with the sizes and colours of the second image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows it crawling toward the viewer, seen from the front and slightly above, so the
four cells form one smooth movement cycle. Each figure is in the same pose and size as the
figure in the same place in the second image. Follow the second image's poses and colours, not
the first image's character: the first image only shows the style.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background. Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close
to the seed's. Detailed, but clear when shown small.
```

**Spider crawling west.** Upload `art/painted/enemies/spider-walk-south.png`, then `art/seeds/enemies/spider-walk-west.png`. Save it in Downloads as `spider-walk-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a giant black spider with red markings and eight
jointed legs, looking exactly the same, in exactly the same painted style, size and lighting as
the first image. Arrange it exactly as the second image: four in one row, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows it crawling to the left, seen in profile from slightly above, so the four cells
form one smooth movement cycle. Each figure is in the same pose and size as the figure in the
same place in the second image. Follow the second image's poses, not the first's: the first
image only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Spider crawling north.** Upload `art/painted/enemies/spider-walk-south.png`, then `art/seeds/enemies/spider-walk-north.png`. Save it in Downloads as `spider-walk-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a giant black spider with red markings and eight
jointed legs, looking exactly the same, in exactly the same painted style, size and lighting as
the first image. Arrange it exactly as the second image: four in one row, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows it crawling away from the viewer, seen from behind and slightly above, so the
four cells form one smooth movement cycle. Each figure is in the same pose and size as the
figure in the same place in the second image. Follow the second image's poses, not the first's:
the first image only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Spider crawling east.** Upload `art/painted/enemies/spider-walk-south.png`, then `art/seeds/enemies/spider-walk-east.png`. Save it in Downloads as `spider-walk-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a giant black spider with red markings and eight
jointed legs, looking exactly the same, in exactly the same painted style, size and lighting as
the first image. Arrange it exactly as the second image: four in one row, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows it crawling to the right, seen in profile from slightly above, so the four cells
form one smooth movement cycle. Each figure is in the same pose and size as the figure in the
same place in the second image. Follow the second image's poses, not the first's: the first
image only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Dark knight walking south (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/dark-knight-walk-south.png`. Save it in Downloads as `dark-knight-walk-south.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a knight in black and
midnight-blue plate armour with a closed helm and steel highlights.

Paint a new sheet of that character in exactly the same painted style and lighting as the first
image, with the sizes and colours of the second image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows him walking toward the viewer, seen from the front and slightly above, so the
four cells form one smooth walk cycle. Each figure is in the same pose and size as the figure in
the same place in the second image. Follow the second image's poses and colours, not the first
image's character: the first image only shows the style.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background. Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close
to the seed's. Detailed, but clear when shown small.
```

**Dark knight walking west.** Upload `art/painted/enemies/dark-knight-walk-south.png`, then `art/seeds/enemies/dark-knight-walk-west.png`. Save it in Downloads as `dark-knight-walk-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a knight in black and midnight-blue plate armour with a
closed helm and steel highlights, looking exactly the same, in exactly the same painted style,
size and lighting as the first image. Arrange it exactly as the second image: four in one row,
each figure whole and separate in its own cell, with wide white gaps between them and round the
edge, nothing touching or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him walking to the left, seen in profile from slightly above, so the four cells
form one smooth walk cycle. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what he looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Dark knight walking north.** Upload `art/painted/enemies/dark-knight-walk-south.png`, then `art/seeds/enemies/dark-knight-walk-north.png`. Save it in Downloads as `dark-knight-walk-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a knight in black and midnight-blue plate armour with a
closed helm and steel highlights, looking exactly the same, in exactly the same painted style,
size and lighting as the first image. Arrange it exactly as the second image: four in one row,
each figure whole and separate in its own cell, with wide white gaps between them and round the
edge, nothing touching or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him walking away from the viewer, seen from behind and slightly above, so the
four cells form one smooth walk cycle. Each figure is in the same pose and size as the figure in
the same place in the second image. Follow the second image's poses, not the first's: the first
image only shows what he looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Dark knight walking east.** Upload `art/painted/enemies/dark-knight-walk-south.png`, then `art/seeds/enemies/dark-knight-walk-east.png`. Save it in Downloads as `dark-knight-walk-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a knight in black and midnight-blue plate armour with a
closed helm and steel highlights, looking exactly the same, in exactly the same painted style,
size and lighting as the first image. Arrange it exactly as the second image: four in one row,
each figure whole and separate in its own cell, with wide white gaps between them and round the
edge, nothing touching or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him walking to the right, seen in profile from slightly above, so the four cells
form one smooth walk cycle. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what he looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Spider fighting.** Upload `art/painted/enemies/spider-walk-south.png`, then `art/seeds/enemies/spider-fight.png`. Save it in Downloads as `spider-fight.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a giant black spider with red markings and eight
jointed legs, looking exactly the same, in exactly the same painted style, size and lighting as
the first image. Arrange it exactly as the second image: four across and two down, each figure
whole and separate in its own cell, with wide white gaps between them and round the edge,
nothing touching or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Every cell shows it rearing up to bite, seen from above. The top row shows two cells facing the
viewer, then two facing to the left; the bottom row shows two facing away from the viewer, then
two facing to the right. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what it looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Dark knight fighting.** Upload `art/painted/enemies/dark-knight-walk-south.png`, then `art/seeds/enemies/dark-knight-fight.png`. Save it in Downloads as `dark-knight-fight.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a knight in black and midnight-blue plate armour with a
closed helm and steel highlights, looking exactly the same, in exactly the same painted style,
size and lighting as the first image. Arrange it exactly as the second image: four across and
two down, each figure whole and separate in its own cell, with wide white gaps between them and
round the edge, nothing touching or overlapping, no text, no labels, no numbers, no grid lines,
no frames.

Every cell shows him fighting with his fists raised, seen from slightly above. The top row shows
two cells facing the viewer, then two facing to the left; the bottom row shows two facing away
from the viewer, then two facing to the right. Each figure is in the same pose and size as the
figure in the same place in the second image. Follow the second image's poses, not the first's:
the first image only shows what he looks like. His hands are empty: no weapon of any kind.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Snake (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/snake.png`. Save it in Downloads as `snake.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a thin red serpent with an
orange belly.

Paint a new sheet of that character in exactly the same painted style and lighting as the first
image, with the sizes and colours of the second image. Arrange it exactly as the second image:
four across and two down, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Every cell shows it slithering, seen from above, two frames in each direction. The top row shows
two cells facing the viewer, then two facing to the left; the bottom row shows two facing away
from the viewer, then two facing to the right. Each figure is in the same pose and size as the
figure in the same place in the second image. Follow the second image's poses and colours, not
the first image's character: the first image only shows the style.

On a plain white background, with no shadow. Crisp clean outlines, soft cel shading, lit from
the upper left, rich colours close to the seed's. Detailed, but clear when shown small.
```

**Snake coiled.** Upload `art/painted/enemies/snake.png`, then `art/seeds/enemies/snake-more.png`. Save it in Downloads as `snake-more.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a thin red serpent with an orange belly, looking
exactly the same, in exactly the same painted style, size and lighting as the first image.
Arrange it exactly as the second image: four in one row, each figure whole and separate in its
own cell, with wide white gaps between them and round the edge, nothing touching or overlapping,
no text, no labels, no numbers, no grid lines, no frames.

Every cell shows it coiled and twisting, seen from above, in exactly the shape of the reference.
Each figure is in the same pose and size as the figure in the same place in the second image.
Follow the second image's poses, not the first's: the first image only shows what it looks like.

On a plain white background, with no shadow.
```

**Spider endings.** Upload `art/painted/enemies/spider-walk-south.png`, then `art/seeds/enemies/spider-endings.png`. Save it in Downloads as `spider-endings.png`.

```text
The first image is a finished sheet of the spider, for what it looks like. The last image is a
seed sheet of new poses: the spider dead and other one-off poses, and one other figure. Paint a
new sheet in exactly the same painted style and lighting, with the spider looking exactly the
same.

Arrange it exactly as the last image: four in one row, each figure whole and separate in its own
cell, with wide white gaps between them and round the edge, nothing touching or overlapping, no
text, no labels, no numbers, no grid lines, no frames. Cell by cell, left to right along the top
row and then the bottom row: 1, the spider dead, its legs curled up under it; 2, the spider seen
from directly above; 3, a hulking hooded figure sinking, with only its head, shoulders and
raised arms showing; 4, the spider seen from directly above. Each one is in the same pose, place
and size as the one in the same place in the last image, so it still fits the game.

Each figure has a small soft shadow under it, as in the reference. On a plain white background.
Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close to the
seed's. Detailed, but clear when shown small.
```

#### Farmer, necromancer and spells (`shape_9_Necro-Farmer-Loraii`)

**Farmer walking south (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/farmer-walk-south.png`. Save it in Downloads as `farmer-walk-south.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a sturdy farmer in a green
shirt, brown trousers and leather boots.

Paint a new sheet of that character in exactly the same painted style and lighting as the first
image, with the sizes and colours of the second image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows him walking toward the viewer, seen from the front and slightly above, so the
four cells form one smooth walk cycle. Each figure is in the same pose and size as the figure in
the same place in the second image. Follow the second image's poses and colours, not the first
image's character: the first image only shows the style.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background. Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close
to the seed's. Detailed, but clear when shown small.
```

**Farmer walking west.** Upload `art/painted/enemies/farmer-walk-south.png`, then `art/seeds/enemies/farmer-walk-west.png`. Save it in Downloads as `farmer-walk-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a sturdy farmer in a green shirt, brown trousers and
leather boots, looking exactly the same, in exactly the same painted style, size and lighting as
the first image. Arrange it exactly as the second image: four in one row, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him walking to the left, seen in profile from slightly above, so the four cells
form one smooth walk cycle. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what he looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Farmer walking north.** Upload `art/painted/enemies/farmer-walk-south.png`, then `art/seeds/enemies/farmer-walk-north.png`. Save it in Downloads as `farmer-walk-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a sturdy farmer in a green shirt, brown trousers and
leather boots, looking exactly the same, in exactly the same painted style, size and lighting as
the first image. Arrange it exactly as the second image: four in one row, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him walking away from the viewer, seen from behind and slightly above, so the
four cells form one smooth walk cycle. Each figure is in the same pose and size as the figure in
the same place in the second image. Follow the second image's poses, not the first's: the first
image only shows what he looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Farmer walking east.** Upload `art/painted/enemies/farmer-walk-south.png`, then `art/seeds/enemies/farmer-walk-east.png`. Save it in Downloads as `farmer-walk-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a sturdy farmer in a green shirt, brown trousers and
leather boots, looking exactly the same, in exactly the same painted style, size and lighting as
the first image. Arrange it exactly as the second image: four in one row, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him walking to the right, seen in profile from slightly above, so the four cells
form one smooth walk cycle. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what he looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Necromancer walking south (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/necromancer-walk-south.png`. Save it in Downloads as `necromancer-walk-south.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a gaunt sorcerer in a long
black robe trimmed with red and gold, a grey hood.

Paint a new sheet of that character in exactly the same painted style and lighting as the first
image, with the sizes and colours of the second image. Arrange it exactly as the second image:
four in one row, each figure whole and separate in its own cell, with wide white gaps between
them and round the edge, nothing touching or overlapping, no text, no labels, no numbers, no
grid lines, no frames.

Each cell shows him walking toward the viewer, seen from the front and slightly above, so the
four cells form one smooth walk cycle. Each figure is in the same pose and size as the figure in
the same place in the second image. Follow the second image's poses and colours, not the first
image's character: the first image only shows the style.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background. Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close
to the seed's. Detailed, but clear when shown small.
```

**Necromancer walking west.** Upload `art/painted/enemies/necromancer-walk-south.png`, then `art/seeds/enemies/necromancer-walk-west.png`. Save it in Downloads as `necromancer-walk-west.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a gaunt sorcerer in a long black robe trimmed with red
and gold, a grey hood, looking exactly the same, in exactly the same painted style, size and
lighting as the first image. Arrange it exactly as the second image: four in one row, each
figure whole and separate in its own cell, with wide white gaps between them and round the edge,
nothing touching or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him walking to the left, seen in profile from slightly above, so the four cells
form one smooth walk cycle. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what he looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Necromancer walking north.** Upload `art/painted/enemies/necromancer-walk-south.png`, then `art/seeds/enemies/necromancer-walk-north.png`. Save it in Downloads as `necromancer-walk-north.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a gaunt sorcerer in a long black robe trimmed with red
and gold, a grey hood, looking exactly the same, in exactly the same painted style, size and
lighting as the first image. Arrange it exactly as the second image: four in one row, each
figure whole and separate in its own cell, with wide white gaps between them and round the edge,
nothing touching or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him walking away from the viewer, seen from behind and slightly above, so the
four cells form one smooth walk cycle. Each figure is in the same pose and size as the figure in
the same place in the second image. Follow the second image's poses, not the first's: the first
image only shows what he looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Necromancer walking east.** Upload `art/painted/enemies/necromancer-walk-south.png`, then `art/seeds/enemies/necromancer-walk-east.png`. Save it in Downloads as `necromancer-walk-east.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a gaunt sorcerer in a long black robe trimmed with red
and gold, a grey hood, looking exactly the same, in exactly the same painted style, size and
lighting as the first image. Arrange it exactly as the second image: four in one row, each
figure whole and separate in its own cell, with wide white gaps between them and round the edge,
nothing touching or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Each cell shows him walking to the right, seen in profile from slightly above, so the four cells
form one smooth walk cycle. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what he looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Necromancer casting.** Upload `art/painted/enemies/necromancer-walk-south.png`, then `art/seeds/enemies/necromancer-fight.png`. Save it in Downloads as `necromancer-fight.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a gaunt sorcerer in a long black robe trimmed with red
and gold, a grey hood, looking exactly the same, in exactly the same painted style, size and
lighting as the first image. Arrange it exactly as the second image: four across and two down,
each figure whole and separate in its own cell, with wide white gaps between them and round the
edge, nothing touching or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Every cell shows him casting a spell with his arms raised, seen from slightly above. The top row
shows two cells facing the viewer, then two facing to the left; the bottom row shows two facing
away from the viewer, then two facing to the right. Each figure is in the same pose and size as
the figure in the same place in the second image. Follow the second image's poses, not the
first's: the first image only shows what he looks like. His hands are empty: no staff and no
weapon.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Farmer endings.** Upload `art/painted/enemies/farmer-walk-south.png`, then `art/seeds/enemies/farmer-endings.png`. Save it in Downloads as `farmer-endings.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a sturdy farmer in a green shirt, brown trousers and
leather boots, looking exactly the same, in exactly the same painted style, size and lighting as
the first image. Arrange it exactly as the second image: four in one row, each figure whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames.

Cell by cell, left to right along the top row and then the bottom row: 1, standing hunched over;
2, thrown backwards; 3, sinking, with only his head, shoulders and raised arms showing, as in
the reference; 4, collapsing. Each figure is in the same pose and size as the figure in the same
place in the second image. Follow the second image's poses, not the first's: the first image
only shows what he looks like.

Feet at the same height in every cell, with a small soft shadow under them, on a plain white
background.
```

**Spell shapes.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/spell-shapes.png`. Save it in Downloads as `spell-shapes.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The last image is a seed sheet of magical shapes. Paint a new sheet from it in exactly
the same painted style and lighting as the first image, with the sizes and colours of the last
image.

Arrange it exactly as the last image: four across and two down, each shape whole and separate in
its own cell, with wide white gaps between them and round the edge, nothing touching or
overlapping, no text, no labels, no numbers, no grid lines, no frames. Cell by cell, left to
right along the top row and then the bottom row: 1, a glowing blue cube; 2, a smaller glowing
blue cube; 3, a glowing blue cube; 4, a glowing blue cube seen from a corner; 5, a glowing
golden pyramid; 6, a smaller glowing golden pyramid; 7, a glowing golden pyramid; 8, a glowing
golden pyramid seen from a corner. Each one is in the same pose, place and size as the one in
the same place in the last image, so it still fits the game.

Each has a small dark shadow under it, as in the reference. On a plain white background. Crisp
clean outlines, soft cel shading, lit from the upper left, rich colours close to the seed's.
Detailed, but clear when shown small.
```

**Spell sparks.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/spell-sparks.png`. Save it in Downloads as `spell-sparks.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The last image is a seed sheet of magical effects. Paint a new sheet from it in exactly
the same painted style and lighting as the first image, with the sizes and colours of the last
image.

Arrange it exactly as the last image: three in one row, with the place on the right left blank
white, each effect whole and separate in its own cell, with wide white gaps between them and
round the edge, nothing touching or overlapping, no text, no labels, no numbers, no grid lines,
no frames. Cell by cell, left to right along the top row and then the bottom row: 1, a shining
red magic ball; 2, a cloud of orange and yellow sparks; 3, a bright golden four-pointed star.
Each one is in the same pose, place and size as the one in the same place in the last image, so
it still fits the game.

A small dark shadow only where the reference has one. On a plain white background. Crisp clean
outlines, soft cel shading, lit from the upper left, rich colours close to the seed's. Detailed,
but clear when shown small.
```

The next two show the three brothers flung through the air by the necromancer's magic. Paint them after all three brothers' walking south sheets.

**Brothers flung by magic.** Upload `art/painted/brothers/julian-south.png`, then `art/painted/brothers/phillip-south.png`, then `art/painted/brothers/kevin-south.png`, then `art/seeds/enemies/spell-brothers.png`. Save it in Downloads as `spell-brothers.png`.

```text
The first three images show finished sheets of the characters, for what they look like. The last
image is a seed sheet of new poses: the brothers flung through the air. Paint a new sheet of the
same characters, looking exactly the same, in exactly the same painted style and lighting.

Arrange it exactly as the last image: four on the top row and one on the bottom row, with the
last three places on the bottom row left blank white, each figure whole and separate in its own
cell, with wide white gaps between them and round the edge, nothing touching or overlapping, no
text, no labels, no numbers, no grid lines, no frames. Cell by cell, left to right along the top
row and then the bottom row: 1, the young man in red, a young man with black shoulder-length
hair, a long-sleeved red tunic, a wide dark leather belt, grey trousers and tan leather boots,
flung through the air; 2, the young man in blue, a young man with brown hair, a blue tunic with
a red sash at the waist, grey trousers and tall blue boots, flung through the air; 3, the young
man in blue falling; 4, the young man in yellow, a slim young man with fair blond hair, a yellow
tunic, grey trousers and yellow boots, falling; 5, the young man in yellow flung through the
air. Each one is in the same pose, place and size as the one in the same place in the last
image, so it still fits the game. Their hands are empty.

No shadows. On a plain white background. Crisp clean outlines, soft cel shading, lit from the
upper left, rich colours close to the seed's. Detailed, but clear when shown small.
```

**Brothers flung, small.** Upload `art/painted/brothers/julian-south.png`, then `art/painted/brothers/phillip-south.png`, then `art/painted/brothers/kevin-south.png`, then `art/seeds/enemies/spell-brothers-small.png`. Save it in Downloads as `spell-brothers-small.png`.

```text
The first three images show finished sheets of the characters, for what they look like. The last
image is a seed sheet of new poses: the brothers shrunk small and tumbling. Paint a new sheet of
the same characters, looking exactly the same, in exactly the same painted style and lighting.

Arrange it exactly as the last image: four in one row, each figure whole and separate in its own
cell, with wide white gaps between them and round the edge, nothing touching or overlapping, no
text, no labels, no numbers, no grid lines, no frames. Cell by cell, left to right along the top
row and then the bottom row: 1, the young man in red, tiny, tumbling; 2, the young man in red,
tiny, tumbling; 3, the young man in blue, tiny, tumbling; 4, the young man in yellow, tiny,
tumbling. Each one is in the same pose, place and size as the one in the same place in the last
image, so it still fits the game. Keep them as small in their cells as in the reference.

No shadows. On a plain white background. Crisp clean outlines, soft cel shading, lit from the
upper left, rich colours close to the seed's. Detailed, but clear when shown small.
```

#### Dragon (`shape_10_Dragon`, 48×40)

**Dragon.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/dragon.png`. Save it in Downloads as `dragon.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The last image is a seed sheet of a dragon. Paint a new sheet from it in exactly the same
painted style and lighting as the first image, with the sizes and colours of the last image.

Arrange it exactly as the last image: three on the top row and two on the bottom row, with the
last place on the bottom row left blank white, each figure whole and separate in its own cell,
with wide white gaps between them and round the edge, nothing touching or overlapping, no text,
no labels, no numbers, no grid lines, no frames. Cell by cell, left to right along the top row
and then the bottom row: 1, the dragon coiled on its rocks, wings raised; 2, the same, its head
moved a little; 3, the same, its head moved a little more; 4, the dragon slumping, wounded; 5,
the dragon dead in a heap on the rocks, with grey smoke rising. Each one is in the same pose,
place and size as the one in the same place in the last image, so it still fits the game. The
dragon is a large orange and bronze dragon with broad leathery wings and a long curved neck, on
a pile of grey rocks, seen from slightly above.

On a plain white background. Crisp clean outlines, soft cel shading, lit from the upper left,
rich colours close to the seed's. Detailed, but clear when shown small.
```

### People in the towns

Seeds in `art/seeds/townsfolk/`, one per sheet, in the sheet's order. Each sheet is its own
character set, so each is painted from the seed, with Julian's sheet for the style.

**Wizard and priest.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/townsfolk/wizard-priest.png`. Save it in Downloads as `wizard-priest.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The last image is a seed sheet of a wizard and a priest. Paint a new sheet from it in
exactly the same painted style and lighting as the first image, with the sizes and colours of
the last image.

Arrange it exactly as the last image: four on the top row and three on the bottom row, with the
last place on the bottom row left blank white, each figure whole and separate in its own cell,
with wide white gaps between them and round the edge, nothing touching or overlapping, no text,
no labels, no numbers, no grid lines, no frames. Cell by cell, left to right along the top row
and then the bottom row: 1, an old wizard with a long white beard, a brown hooded robe and a
wooden staff, standing; 2, the same wizard, standing; 3, a tall shimmering column of golden
magic sparkles; 4, an elderly priest with grey hair, a black robe and a red sash, standing; 5,
the same priest, standing; 6, the same priest leaning back, one arm raised; 7, the same priest
crouching. Each one is in the same pose, place and size as the one in the same place in the last
image, so it still fits the game. Seen from slightly above. Any hands that hold nothing in the
reference stay empty.

Each figure has a small soft shadow under it, as in the reference. On a plain white background.
Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close to the
seed's. Detailed, but clear when shown small.
```

**Royal set.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/townsfolk/royal-set.png`. Save it in Downloads as `royal-set.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The last image is a seed sheet of people of the royal court. Paint a new sheet from it in
exactly the same painted style and lighting as the first image, with the sizes and colours of
the last image.

Arrange it exactly as the last image: four across and two down, each figure whole and separate
in its own cell, with wide white gaps between them and round the edge, nothing touching or
overlapping, no text, no labels, no numbers, no grid lines, no frames. Cell by cell, left to
right along the top row and then the bottom row: 1, a palace guard in green livery holding a
tall halberd; 2, the same guard; 3, a young woman with long light-brown hair in a pale blue
gown; 4, the same young woman; 5, a crowned figure in a red cloak and white robes, floating at a
slant as in the reference; 6, the same crowned figure; 7, a man in a dark navy coat; 8, a woman
in a pale blue and white gown with a long veil. Each one is in the same pose, place and size as
the one in the same place in the last image, so it still fits the game. Seen from slightly
above. Any hands that hold nothing in the reference stay empty.

Each figure has a small soft shadow under it, as in the reference. On a plain white background.
Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close to the
seed's. Detailed, but clear when shown small.
```

**Innkeeper.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/townsfolk/bartender.png`. Save it in Downloads as `bartender.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The last image is a seed sheet of an innkeeper. Paint a new sheet from it in exactly the
same painted style and lighting as the first image, with the sizes and colours of the last
image.

Arrange it exactly as the last image: four across and two down, each figure whole and separate
in its own cell, with wide white gaps between them and round the edge, nothing touching or
overlapping, no text, no labels, no numbers, no grid lines, no frames. Cell by cell, left to
right along the top row and then the bottom row: 1, a grey-haired innkeeper in an orange shirt
and green trousers, standing; 2, the same, standing; 3, the same, walking; 4, the same, turning;
5, the same, walking; 6, the same, walking; 7, the same, staggering with one arm raised; 8, the
same, hunched over. Each one is in the same pose, place and size as the one in the same place in
the last image, so it still fits the game. Seen from slightly above. Any hands that hold nothing
in the reference stay empty.

Each figure has a small soft shadow under it, as in the reference. On a plain white background.
Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close to the
seed's. Detailed, but clear when shown small.
```

**Witch.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/townsfolk/witch.png`. Save it in Downloads as `witch.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The last image is a seed sheet of a witch and her end. Paint a new sheet from it in
exactly the same painted style and lighting as the first image, with the sizes and colours of
the last image.

Arrange it exactly as the last image: four across and two down, each figure whole and separate
in its own cell, with wide white gaps between them and round the edge, nothing touching or
overlapping, no text, no labels, no numbers, no grid lines, no frames. Cell by cell, left to
right along the top row and then the bottom row: 1, an old witch with a green face, a grey
hooded cloak over black robes, standing; 2, the same witch, standing; 3, the same witch,
turning; 4, the same witch, turning; 5, a tall column of orange and red fire; 6, black ashes
falling over small flames; 7, the witch burning down to a dark skeleton holding a staff; 8, her
pale grey ghost, fading away. Each one is in the same pose, place and size as the one in the
same place in the last image, so it still fits the game. Seen from slightly above. Any hands
that hold nothing in the reference stay empty.

Each figure has a small soft shadow under it, as in the reference. On a plain white background.
Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close to the
seed's. Detailed, but clear when shown small.
```

**Ranger and beggar.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/townsfolk/ranger-beggar.png`. Save it in Downloads as `ranger-beggar.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The last image is a seed sheet of a ranger and a beggar. Paint a new sheet from it in
exactly the same painted style and lighting as the first image, with the sizes and colours of
the last image.

Arrange it exactly as the last image: four across and two down, each figure whole and separate
in its own cell, with wide white gaps between them and round the edge, nothing touching or
overlapping, no text, no labels, no numbers, no grid lines, no frames. Cell by cell, left to
right along the top row and then the bottom row: 1, a ranger in a dark green hooded cloak over a
blue tunic, standing; 2, the same ranger; 3, the same ranger with one arm raised high; 4, the
same ranger crouching; 5, a beggar in ragged grey robes sitting cross-legged; 6, the same
beggar; 7, the same beggar sitting, wounded; 8, the same beggar slumped over on the ground. Each
one is in the same pose, place and size as the one in the same place in the last image, so it
still fits the game. Seen from slightly above. Any hands that hold nothing in the reference stay
empty.

Each figure has a small soft shadow under it, as in the reference. On a plain white background.
Crisp clean outlines, soft cel shading, lit from the upper left, rich colours close to the
seed's. Detailed, but clear when shown small.
```

### Things to ride

Seeds in `art/seeds/mounts/`.

**Turtle (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/mounts/turtle-0-7.png`. Save it in Downloads as `turtle-0-7.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a giant sea turtle with a
grey stone-patterned shell and green flippers, small white splashes round it.

Paint a new sheet of that character in exactly the same painted style and lighting as the first
image, with the sizes and colours of the second image. Arrange it exactly as the second image:
four across and two down, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Every cell shows it swimming, seen from directly above, turned to the same direction as the
turtle in the same place in the second image. Each figure is in the same pose and size as the
figure in the same place in the second image. Follow the second image's poses and colours, not
the first image's character: the first image only shows the style. Keep the small white splashes
as separate specks close round the turtle.

On a plain white background, with no shadow. Crisp clean outlines, soft cel shading, lit from
the upper left, rich colours close to the seed's. Detailed, but clear when shown small.
```

**Turtle, second stroke.** Upload `art/painted/mounts/turtle-0-7.png`, then `art/seeds/mounts/turtle-8-15.png`. Save it in Downloads as `turtle-8-15.png`.

```text
The first image is a finished sheet of a character; the second image is a seed sheet of new
poses.

Paint a new sheet of the same character, a giant sea turtle with a grey stone-patterned shell
and green flippers, small white splashes round it, looking exactly the same, in exactly the same
painted style, size and lighting as the first image. Arrange it exactly as the second image:
four across and two down, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Every cell shows it swimming, seen from directly above, turned to the same direction as the
turtle in the same place in the second image, its flippers at the next point of the stroke. Each
figure is in the same pose and size as the figure in the same place in the second image. Follow
the second image's poses, not the first's: the first image only shows what it looks like. Keep
the small white splashes as separate specks close round the turtle.

On a plain white background, with no shadow.
```

**Raft and swan.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/mounts/raft-swan.png`. Save it in Downloads as `raft-swan.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The last image is a seed sheet of two things to ride. Paint a new sheet from it in
exactly the same painted style and lighting as the first image, with the sizes and colours of
the last image.

Arrange it exactly as the last image: two in one row, each item whole and separate in its own
cell, with wide white gaps between them and round the edge, nothing touching or overlapping, no
text, no labels, no numbers, no grid lines, no frames. Cell by cell, left to right along the top
row and then the bottom row: 1, a small square raft of wooden logs lashed with rope, seen from
directly above, with a few white splashes; 2, a large golden swan with orange and yellow
feathers, seen from the side, swimming. Each one is in the same pose, place and size as the one
in the same place in the last image, so it still fits the game.

A small soft shadow only under the swan. On a plain white background. Crisp clean outlines, soft
cel shading, lit from the upper left, rich colours close to the seed's. Detailed, but clear when
shown small.
```

**Giant bird.** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/mounts/bird.png`. Save it in Downloads as `bird.png`.

```text
The first image is a finished sheet of a different character: use it only for the painting
style. The second image is a seed sheet of the character to paint, a giant golden eagle with
fiery orange and yellow feathers, wings spread.

Paint a new sheet of that character in exactly the same painted style and lighting as the first
image, with the sizes and colours of the second image. Arrange it exactly as the second image:
four across and two down, each figure whole and separate in its own cell, with wide white gaps
between them and round the edge, nothing touching or overlapping, no text, no labels, no
numbers, no grid lines, no frames.

Every cell shows it flying, seen from directly above, wings spread, turned to the same direction
as the bird in the same place in the second image. Each figure is in the same pose and size as
the figure in the same place in the second image. Follow the second image's poses and colours,
not the first image's character: the first image only shows the style.

On a plain white background, with no shadow. Crisp clean outlines, soft cel shading, lit from
the upper left, rich colours close to the seed's. Detailed, but clear when shown small.
```

### Not seeded

- **`shape_12_Snake-Salamander`:** the game's table of sprite files (`cfiles` in `fmain2.c`)
  loads it from the same disk blocks as Julian's, so it holds an exact copy of Julian's frames,
  not a snake and a salamander. There is nothing new to seed.
- **Backgrounds, map tiles, the title pictures and the fonts:** these aren't sprites. Painting
  them is a different job, since tiles have to join seamlessly.

## Making a seed sheet

`utility/sprites/seedsheet.c` takes frames from a sheet in `assets/`, enlarges them with no
smoothing, and lays them out in a grid on white with wide gutters.

```bash
gcc -O2 $(sdl2-config --cflags) utility/sprites/seedsheet.c $(sdl2-config --libs) -lSDL2_image -o /tmp/seedsheet
```

```bash
/tmp/seedsheet assets/shape_0_Julian_16x32_x67.png julian-south.png 16 32 0 8 4 8 96
```

To make every seed in `art/seeds/` again:

```bash
sh utility/sprites/make-seeds.sh
```

The arguments, in order: the sheet, the output, the frame width and height, the first frame, how
many frames, columns, zoom and gutter. That example is Julian's eight frames walking south, four
across and two down, at 8×, with 96-pixel gutters: a 992×800 image. The first frame can instead
be a list of frames such as `0,2,4,6`, with a count of 0; the enemy seeds use this to pick out one
of the two creatures that share a sheet.

The sheets in `assets/` are named `shape_<n>_<name>_<width>x<height>_x<frames>.png`, with the
frames stacked from top to bottom. Keep to one animation per seed, eight figures at most: more
cells come out cramped, and the style drifts from cell to cell.
