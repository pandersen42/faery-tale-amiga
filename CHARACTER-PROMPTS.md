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

The ones above are for figures. For sheets of items (the weapons, the arrows, the bolts), whose
cells show one object at different angles:

**An item sheet has items pointing the wrong way** (an arrowhead, a blade's tip or a bolt's tail
at the wrong end, or a row copied from another row):

```text
Paint the same image again with every item turned to match the item in the same place in the
reference image, cell by cell. The rows are not copies of each other: check each cell's own
reference item and put its tip at the same end.
```

**An item sheet has items at the wrong angle or length:**

```text
Paint the same image again with each item lying at exactly the same angle and length as the item
in the same place in the reference image, only painted with more detail.
```

**ChatGPT refuses an item sheet** (a message about its guardrails instead of a picture):

```text
These are small still-life inventory icons for a family fantasy video game: plain objects lying
on a white page, nobody holding or using them. Please paint the sheet as described.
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
| Julian | Done: all four directions, in `art/painted/brothers/` and in the game | Done: all four directions, in `art/painted/brothers/` and in the game |
| Phillip | Done: all four directions, in `art/painted/brothers/` and in the game | Done: all four directions, in `art/painted/brothers/` and in the game |
| Kevin | Done: all four directions, in `art/painted/brothers/` and in the game | Done: all four directions, in `art/painted/brothers/` and in the game |

### Julian fighting

**Julian fighting south** (sheet frames 32–38). Upload `art/painted/brothers/julian-south.png`, then `art/seeds/brothers/julian-fight-south.png`. Save it in Downloads as `julian-fight-south.png`.

**Done:** 10 November 2026, 11:42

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

**Done:** 10 November 2026, 11:50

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

**Done:** 10 November 2026, 13:12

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

**Done:** 10 November 2026, 14:12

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

**Done:** 10 November 2026, 15:11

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

**Done:** 10 November 2026, 16:12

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

**Done:** 10 November 2026, 17:29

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

**Done:** 10 November 2026, 17:59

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

**Done:** 10 November 2026, 18:29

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

**Done:** 10 November 2026, 18:59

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

**Done:** 10 November 2026, 19:28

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

**Done:** 10 November 2026, 19:59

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

**Done:** 10 November 2026, 20:32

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

**Done:** 10 November 2026, 20:59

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

**Done:** 10 November 2026, 21:29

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

**Done:** 10 November 2026, 21:59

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

**Done:** 10 November 2026, 22:29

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

**Done:** 10 November 2026, 23:00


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

**Done:** 10 November 2026, 23:29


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

**Done:** 10 November 2026, 23:59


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

**Done:** 11 November 2026, 00:29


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

**Done:** 11 November 2026, 00:59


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

**Done:** 11 November 2026, 01:29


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

**Done:** 11 November 2026, 06:29, the top row only (frames 80–83, the bow at rest, which include 81 and 83 for walking). The prompt went through this time. On the bottom row ChatGPT mirrored cells 5 and 6, with the grip on the left where the seed has it on the right, and cell 8 is too small in the seed to check; the follow-up for items pointing the wrong way was refused with the guardrails message. So frames 84–87, the bow drawn, keep the original pixels.

**Tried:** 11 November 2026, 01:59. ChatGPT refused the prompt twice, in two new chats, saying it "may violate our guardrails around harassment, discrimination, bullying, or similar prohibited content". No sheet was made. To be tried again with the follow-up for a refused item sheet.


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

**Done:** 11 November 2026, 02:29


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

**Done:** 11 November 2026, 06:34. The second try, in a new chat, was right first time: every arrowhead at the seed's red end, the bottom row pointing the other way.

**Tried:** 11 November 2026, 02:59. ChatGPT's sheet had the top row right, but the bottom row copied the top row's directions, so all four arrows there point the wrong way (the seed's bottom row has the heads at the opposite end). The follow-up for figures drifting from the seed was sent once; it mentions arms and legs, so ChatGPT replied in words and painted nothing. The rejected sheet is in Downloads as `arrows-rejected.png`, not used. To be tried again with the follow-up for items pointing the wrong way.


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

**Done:** 11 November 2026, 03:29. Packed with `--glow`, so packframes keeps the bolts' white cores instead of cutting them out as paper.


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

**Bow carried while walking** (objects frame 30). While a brother walks with the bow, the game
shows it slung, from frames 30, 81 and 83; 81 and 83 are in the bow sheet above. Upload
`art/seeds/weapons/bow-walking.png`. Save it in Downloads as `bow-walking.png`.

**Done:** 11 November 2026, 04:01


```text
A single painted game item on a plain white background, in the middle of the image, the same
size, angle and place as in the reference image, with no text, no labels, no frames, no hands
and no shadow: a wooden longbow with its string, the same shape, angle and colours as the
reference. Crisp clean outlines, soft cel shading, lit from the upper left, colours close to the
reference's. Detailed, but clear when shown small.
```

### Before painted weapons can be used

- **The grip has to stay where the original had it.** The game places each weapon frame by its
  corner, so the brother's hand lines up with the original grip. The packing tool lines frames up
  by the feet, which suits people but not weapons: it needs a mode that lines each painted item up
  with the original's outline instead.
- **The walking bow is different.** While a brother walks with the bow, the game shows it slung,
  using objects frames 30, 81 and 83, not the shooting frames; frame 30 has its own prompt above.
- **The magic bolt's burst** (frame 88) is a single still picture, so it moved to Draw Things:
  see `DRAWTHINGS-GRAPHICS.md`.

## Everything else

Every other sprite left for ChatGPT has seed sheets in `art/seeds/`, and every seed has a complete
prompt below. (What Draw Things paints instead is in `DRAWTHINGS-GRAPHICS.md`.)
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

**Done:** 11 November 2026, 04:29. Its frames are not consecutive, so frames 39, 47, 55 and 63–66 were copied from the sheet into one strip, packed together, and the result split into four hires.c strips: 39, 47, 55 and 63–66.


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

**Done:** 11 November 2026, 04:59. Packed and split the same way as Julian's: strips 39, 47, 55 and 63–66.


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

**Done:** 11 November 2026, 05:29, except frame 66 (cell 7, asleep). ChatGPT painted him lying sideways across the cell, not seen from above lengthwise as in the seed, and still did after the follow-up for figures drifting from the seed. So only frames 39, 47, 55 and 63–65 are in the game (strips 39, 47, 55 and 63–65); frame 66 keeps the original pixels. The second attempt is in Downloads as `kevin-falling-2.png`, not used.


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

### Objects

Seeds in `art/seeds/objects/`, from the objects sheet (`shape_3_Objects`, 16×16): the things lying
on the ground or carried, such as keys, food, gold, chests, potions, a scroll, gems and a skull.
Many frames hold **two small items**, one in the top half of the cell and one in the bottom half:
the game shows each half on its own, so they have to stay apart. Frames 97 and 98 are empty and
have no seed.

**Painted with Draw Things.** Objects don't animate, so they are painted one at a time on this
Mac, with no sheet to upload. `utility/sprites/items.txt` lists the 42 objects lying about the
world: each one's frame, which half of it, and what it is (from `inv_list` and `obytes` in the
game's source). With Draw Things open, its API server on (HTTP, port 7860), Qwen Image Edit 2511
chosen and the Image Edit 2511 Lightning LoRA added, run from the repo root:

    sh utility/sprites/paintitems.sh

It makes a seed of each object alone in `art/seeds/objects/single/` and paints it into
`art/painted/objects/raw/<object>-1987.png`, about two to three minutes each, skipping any already
done; `sh utility/sprites/paintitems.sh 2024 herb` paints one object again with another seed.
Then `sh utility/sprites/packitems.sh` cuts each painting out, fits it where the original object
sits, adds a soft shadow and writes the strips in `assets/hires/` that the game draws (F10), with
previews in `art/painted/objects/`. To use another seed's painting for an object, or none, name it
in `art/painted/objects/chosen.txt` (`herb 2024`, or `herb -`).

**Done:** 9 November 2026: all 42 objects, in the game; the parchment scrap was painted by Draw
Things on 11 November (see DRAWTHINGS-GRAPHICS.md). Frame 30, the bow carried while walking, is
under Weapons. What is left on the objects sheet is below.

**Objects 100–101.** Two frames of the same small figure. Upload
`art/painted/brothers/julian-south.png`, then `art/seeds/objects/items-100-101.png`. Save it in
Downloads as `items-100-101.png`.

**Done:** 11 November 2026, 06:59. In `art/painted/objects/`.

```text
The first image is a finished sheet of a character: use it only for the painting style. The
second image is a seed sheet of small items from a medieval fantasy adventure game.

Paint a new sheet of the same items in exactly the same painted style and lighting as the first
image. Arrange it exactly as the second image: two in one row, each cell whole and separate in
its own cell, with wide white gaps between them and round the edge, nothing touching or
overlapping, no text, no labels, no numbers, no grid lines, no frames. Every item is painted as
a detailed version of exactly what is shown in the same place in the second image: the same
shape, colours, size and position in its cell. No hands, no table, no scenery.

A small soft shadow only where the second image has one, on a plain white background. Crisp
clean outlines, soft cel shading, lit from the upper left, rich colours close to the seed's.
Detailed, but clear when shown small.
```

**Objects 111–113: a brother falling into a pit.** When a brother falls into a pit, the game
shows three frames of his own sheet, then these three (`fallstates`, `fmain2.c`): his dark
silhouette seen from above, dropping away, smaller in each until it is a speck. All three
brothers use them. Frame 114, the blue and red keys, is painted with the objects above. Frame 115,
a small figure in blue and orange, is never drawn by the game (no code sets it), so it is left
as it is. Upload `art/painted/brothers/julian-south.png`, then `art/seeds/objects/items-111-113.png`.
Save it in Downloads as `items-111-113.png`.

**Done:** 12 November 2026, 07:29. In `art/painted/objects/`. Passed the checklist first time. Frame 111 was packed on its own at its measured scale (0.681), frames 112 and 113 at the sheet's (0.426): at one scale the nearest figure was half as large again as the original and clipped at both sides.

The first try (11 November 2026, 07:03) had the four frames 111–113 and 115 unnamed, and ChatGPT
painted twigs, a boy climbing out of a hole, then a cat, a kitten and a rat; it was not used.

```text
The first image is a finished sheet of a character: use it only for the painting style. The
second image is a seed sheet of three small pictures from a medieval fantasy adventure game: a
man falling down a deep pit, seen from straight above, as he drops away from us.

Paint a new sheet of the same three pictures in exactly the same painted style and lighting as
the first image. Arrange it exactly as the second image: three in one row, each whole and
separate in its own cell, with wide white gaps between them and round the edge, nothing touching
or overlapping, no text, no labels, no numbers, no grid lines, no frames. Each one is the same
shape, size and position in its cell as in the second image.

The first is the falling man's dark silhouette, arms and legs flung out as in the second image,
a dark slate-grey shape with no face or clothes showing, seen from above. The second is the same
silhouette much smaller and further down, arms out. The third is a tiny dark speck, the same
size as in the second image. No pit, no walls, no ground, no shadow: plain white round them.
Crisp clean outlines, soft cel shading, lit from the upper left. Clear when shown small.
```

### Enemies

Seeds in `art/seeds/enemies/`. The enemy sheets share the brothers' layout, but each holds **two
creatures on alternate frames**, so each creature walks with four frames a direction, not eight.
The seeds pick out one creature at a time.

#### Hooded brutes (`shape_6_Ogre`)

**Grey brute walking south (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/ogre-grey-walk-south.png`. Save it in Downloads as `ogre-grey-walk-south.png`.

**Done:** 11 November 2026, 07:37. In `art/painted/enemies/`; frames 0, 2, 4 and 6.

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

**Done:** 11 November 2026, 07:58. In `art/painted/enemies/`; frames 8, 10, 12 and 14.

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

**Done:** 11 November 2026, 08:01. In `art/painted/enemies/`; frames 16, 18, 20 and 22.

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

**Done:** 11 November 2026, 08:26. In `art/painted/enemies/`; frames 24, 26, 28 and 30.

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

**Done:** 11 November 2026, 08:30. In `art/painted/enemies/`; frames 32, 34, 36 and 38. ChatGPT offered two versions; the first, whose crouch is nearer the seed's, was kept.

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

**Done:** 11 November 2026, 08:57. In `art/painted/enemies/`; frames 40, 42, 44 and 46. The lunging figures are shorter than the seed's, so the measured scale made them too big; packed with `--scale=0.43`, close to the walk's. The front fist still reaches the frame's left edge, as the original's does.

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

**Done:** 11 November 2026, 09:02. In `art/painted/enemies/`; frames 48, 50, 52 and 54. Packed with `--scale=0.452`, the walk's scale, so it stays the same size.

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

**Done:** 11 November 2026, 09:27. In `art/painted/enemies/`; frames 56, 58, 60 and 62. Packed with `--scale=0.452`, the walk's scale.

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

**Done:** 11 November 2026, 09:30. In `art/painted/enemies/`; frames 1, 3, 5 and 7. Packed with `--scale=0.452`, the grey brute's scale: the measured one (0.49) cut off its fists.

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

**Done:** 11 November 2026, 09:57. In `art/painted/enemies/`; frames 9, 11, 13 and 15. Packed with `--scale=0.452`, the brutes' scale.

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

**Done:** 11 November 2026, 10:00. In `art/painted/enemies/`; frames 17, 19, 21 and 23. Packed at its measured scale (0.439): ChatGPT drew this sheet larger, so the brutes' fixed 0.452 would have made it too tall.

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

**Done:** 11 November 2026, 10:27. In `art/painted/enemies/`; frames 25, 27, 29 and 31. Packed with `--scale=0.452`, as the west walk.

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

**Done:** 11 November 2026, 10:30. In `art/painted/enemies/`; frames 33, 35, 37 and 39.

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

**Done:** 11 November 2026, 10:57. In `art/painted/enemies/`; frames 41, 43, 45 and 47. Packed with `--scale=0.434`, the south fight's scale: the lunging figures measured larger.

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

**Done:** 11 November 2026, 11:01. In `art/painted/enemies/`; frames 49, 51, 53 and 55. Packed with `--scale=0.452`, the brown walks' scale for a painting of the same size: measured, the figures came out larger.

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

**Done:** 11 November 2026, 11:27. In `art/painted/enemies/`; frames 57, 59, 61 and 63. Packed with `--scale=0.434`, the other fights' scale: the measured 0.483 cut off the punch and the falling figure's head. The punching fist reaches the frame's right edge, as the original's does.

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

**Done:** 11 November 2026, 11:31. In `art/painted/enemies/`; frames 0, 2, 4 and 6, at the measured scale (0.504). ChatGPT painted a wide 2508 x 627 sheet.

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

**Done:** 11 November 2026, 11:57. In `art/painted/enemies/`; frames 8, 10, 12 and 14. Packed with `--scale=0.504`, the south sheet's scale for a painting of the same size: the measured 0.555 made it larger and cut off the robe's tail.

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

**Done:** 11 November 2026, 12:00. In `art/painted/enemies/`; frames 16, 18, 20 and 22, at the measured scale (0.479) for this 1867 x 842 painting.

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

**Done:** 11 November 2026, 12:26. In `art/painted/enemies/`; frames 24, 26, 28 and 30. Packed with `--scale=0.504`, the south sheet's scale for a painting of the same size, as the west one: measured, it came out larger.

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

**Done:** 11 November 2026, 12:30. In `art/painted/enemies/`; frames 1, 3, 5 and 7, at the measured scale (0.482). Packed with `--pale`, added to packframes for this: without it the skull's highlight and the pelvis were cut out as paper and the ankle bones turned to shadow. Pack the other skeleton sheets with `--pale` too.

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

**Done:** 11 November 2026, 12:57. In `art/painted/enemies/`; frames 9, 11, 13 and 15, at the measured scale (0.486), with `--pale`.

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

**Done:** 11 November 2026, 13:00. In `art/painted/enemies/`; frames 17, 19, 21 and 23, with `--pale`, at the measured scale (0.461): ChatGPT drew these a little taller, so the south sheet's 0.482 would have cut off the skulls.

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

**Done:** 11 November 2026, 13:26. In `art/painted/enemies/`; frames 25, 27, 29 and 31, with `--pale` and `--scale=0.465`: at the measured 0.482 the fourth skull touched the top of the frame.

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

**Done:** 11 November 2026, 13:30. In `art/painted/enemies/`; frames 32, 34, 40, 42, 48, 50, 56 and 58, at the measured scale (0.719): ChatGPT squeezed the two rows into a 1774 x 887 sheet and drew the figures smaller, so the number is higher than the walks' but the wraith comes out the same size.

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

**Done:** 11 November 2026, 13:56. In `art/painted/enemies/`; frames 33, 35, 41, 43, 49, 51, 57 and 59, with `--pale` and `--scale=0.60`: at the measured 0.615 the skulls seen from behind touched the top of the frame. The punches are bolder than the seed's; the fists reach the frame's edge, as the originals' arms do.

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

**Done:** 11 November 2026, 14:00. In `art/painted/enemies/`; frames 36, 37, 44, 45, 52, 53, 60 and 61, at the measured scale (0.603). ChatGPT painted the hooded brute in all eight cells; in the original the odd frames have a grey, skull-like head.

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

**Done:** 11 November 2026, 14:20. In `art/painted/enemies/`; frames 38, 39, 46, 47, 54, 55, 62 and 63, with `--pale` and `--scale=0.57`: the measured 0.665 (the cells range from 0.57 to 0.82, being heaps, shreds and figures) cut off the brute, the shreds and the falling skeleton.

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

All six spider sheets were packed again on 12 November 2026, at the scales given below. ChatGPT painted a tall soft shadow under the spider, reddish grey under the fangs. Its top rows lay above the band where packframes looks for shadow, so they were kept as opaque pale paint and showed as a white slab under every spider on a dark cave floor. packframes now grows the shadow up into the pale grey joined to it, in the lower half of the figure.

**Spider crawling south (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/enemies/spider-walk-south.png`. Save it in Downloads as `spider-walk-south.png`.

**Done:** 11 November 2026, 14:35. In `art/painted/enemies/`; frames 0, 2, 4 and 6. Packed with `--scale=0.472`, the low end of its measured range: at the measured 0.512 the legs ran off the sides of the frame.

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

**Done:** 11 November 2026, 14:50. In `art/painted/enemies/`; frames 8, 10, 12 and 14. Packed with `--scale=0.45`, near the south sheet's 0.472: ChatGPT drew the profile low and long, so the measured 0.361 made it much smaller than the original.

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

**Done:** 11 November 2026, 15:05. In `art/painted/enemies/`; frames 16, 18, 20 and 22. Packed with `--scale=0.472`, the south sheet's scale: at the measured 0.504 the legs touched the sides of the frame.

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

**Done:** 11 November 2026, 15:20. In `art/painted/enemies/`; frames 24, 26, 28 and 30. Packed with `--scale=0.45`, as the west sheet: the measured 0.359 made it much smaller than the original.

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

**Done:** 11 November 2026, 16:57. In `art/painted/enemies/`; frames 1, 3, 5 and 7. Packed at the measured scale, 0.499. (The first try at 15:24 stopped when ChatGPT's uploads failed; the hourly retry found them working again.)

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

**Done:** 11 November 2026, 17:08. In `art/painted/enemies/`; frames 9, 11, 13 and 15. Packed with `--scale=0.499`, as the south sheet: the measured 0.524 put the second helm against the top edge.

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

**Done:** 11 November 2026, 17:21. In `art/painted/enemies/`; frames 17, 19, 21 and 23. Packed with `--scale=0.499`, the south and west sheets' scale (measured, 0.496 to 0.501).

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

**Done:** 11 November 2026, 17:36. In `art/painted/enemies/`; frames 25, 27, 29 and 31, at the measured scale (0.460): ChatGPT drew this sheet larger, so the other sheets' 0.499 cut off the helms.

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

**Done:** 11 November 2026, 17:54. In `art/painted/enemies/`; frames 32, 34, 40, 42, 48, 50, 56 and 58, at the measured scale (0.540).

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

**Done:** 11 November 2026, 18:08. In `art/painted/enemies/`; frames 33, 35, 41, 43, 49, 51, 57 and 59, at the measured scale (0.643). ChatGPT painted a boxer's guard, both fists up, where the seed's arms reach out; the facings and order are the seed's.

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

**Done:** 11 November 2026, 18:21. In `art/painted/enemies/`; frames 36, 37, 44, 45, 52, 53, 60 and 61, at the measured scale (0.703). Passed the checklist first time.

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

**Done:** 11 November 2026, 18:35. In `art/painted/enemies/`; frames 39, 47 and 63, at the measured scale (0.372). Frame 55 is empty in the original, and ChatGPT left its cell empty too, so the sheet was packed in two crops (cells 0 and 1, then cell 3) at the one scale.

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

**Done:** 11 November 2026, 18:55. In `art/painted/enemies/`; frames 38, 46, 54 and 62, at the measured scale (0.438). Passed the checklist first time.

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

**Done:** 11 November 2026, 19:05. In `art/painted/enemies/`; frames 0, 2, 4 and 6, at the measured scale (0.506). Passed the checklist first time; the trousers are brown, as the prompt asks, where the seed's are green.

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

**Done:** 11 November 2026, 19:32. In `art/painted/enemies/`; frames 8, 10, 12 and 14, at the measured scale (0.462). Passed the checklist first time.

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

**Done:** 11 November 2026, 19:36. In `art/painted/enemies/`; frames 16, 18, 20 and 22, at the measured scale (0.475). Passed the checklist first time.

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

**Done:** 11 November 2026, 19:50. In `art/painted/enemies/`; frames 24, 26, 28 and 30, at the measured scale (0.434). Passed the checklist first time.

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

**Done:** 11 November 2026, 20:05. In `art/painted/enemies/`; frames 1, 3, 5 and 7. Packed with `--scale=0.444`, the low end of its measured range: at the measured 0.463 the hoods touched the top of the frame. Passed the checklist first time.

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

**Done:** 11 November 2026, 20:19. In `art/painted/enemies/`; frames 9, 11, 13 and 15. Packed with `--scale=0.40`: at the measured 0.428, and at 0.413, the hoods ran off the top of the frame. Passed the checklist first time.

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

**Done:** 11 November 2026, 20:34. In `art/painted/enemies/`; frames 17, 19, 21 and 23. Packed with `--scale=0.435`: at the measured 0.456 the hoods touched the top of the frame, and 0.435 leaves the same headroom as the south and west sheets. Passed the checklist first time.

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

**Done:** 11 November 2026, 20:50. In `art/painted/enemies/`; frames 25, 27, 29 and 31. Packed with `--scale=0.42`: at the measured 0.452 the hoods ran off the top of the frame, and 0.42 leaves the same headroom as the west sheet. Passed the checklist first time.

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

**Done:** 11 November 2026, 21:05. In `art/painted/enemies/`; frames 33, 35, 41, 43, 49, 51, 57 and 59. Packed with `--scale=0.55`: ChatGPT raised the arms higher than the seed's, so at the measured 0.582 the hands ran off the top of six frames; at 0.55 every hand fits and the hoods sit a little below the walk's. Passed the checklist first time.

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

**Done:** 11 November 2026, 21:19. In `art/painted/enemies/`; frames 38, 46, 54 and 62. Packed with `--scale=0.47`, between the west and north walks' scales: at the measured 0.498 the flung arm and the collapsing head touched the top of the frame. Cell 1 stands leaning back with an arm out rather than hunched, close to the seed's pose. Passed the checklist first time.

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

**Done:** 11 November 2026, 21:34. In `art/painted/enemies/`; frames 40, 42, 44, 45, 48, 50, 52 and 53. Packed with `--float --scale=0.60`. `--float`, added to packframes for this, leaves the original's black shadow out of the measuring: the shapes hover over it a few rows up, so without it each painted shape was placed on the original's shadow and its own shadow ran off the frame. At the measured 0.497 the shapes came out about a quarter smaller than the originals. Pack the spell sparks with `--float` too if they hover. Passed the checklist first time.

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

**Done:** 11 November 2026, 21:49. In `art/painted/enemies/`; frames 37, 47 and 63, at the measured scale (0.542). Packed twice, with `--float` and with `--float --glow`, and put together: the sparks from either, the star from the `--glow` run (it keeps the white core), and the ball from the plain run with its highlight filled in from the `--glow` run above the gap to its shadow, lowered 50 pixels so its shadow lies on the original's. `--glow` alone turned the ball's soft shadow into a pale grey ellipse, the white "shadow" seen under the spiders. Passed the checklist first time.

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

**Done:** 11 November 2026, 22:05. In `art/painted/enemies/`; frames 32, 36, 39, 55 and 56, at the measured scale (0.536). Passed the checklist first time.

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

**Done:** 11 November 2026, 22:20. In `art/painted/enemies/`; frames 34, 58, 60 and 61, at the measured scale (0.533). Passed the checklist first time.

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

**Done:** 11 November 2026, 22:36.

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

**Done:** 9 November 2026, with Draw Things, in the game. The standing characters (the wizard,
priest, guards, princess, king, noble, sorceress, bartender, witch, spectre, ghost, ranger and
beggar, sheets 13 to 17) don't walk, so each frame is painted on its own:
`utility/sprites/figures.txt` lists them, `sh utility/sprites/paintfigures.sh` paints them into
`art/painted/figures/raw/`, and `sh utility/sprites/packfigures.sh` fits them to the originals
and writes the strips in `assets/hires/`. Talking frames share the still frame's painting. To use
another seed's painting, or none, name it in `art/painted/figures/chosen.txt` (`witch-ashes 7`).

### Things to ride

Seeds in `art/seeds/mounts/`.

**Turtle (first).** Upload `art/painted/brothers/julian-south.png`, then `art/seeds/mounts/turtle-0-7.png`. Save it in Downloads as `turtle-0-7.png`.

**Done:** 11 November 2026, 22:50.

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

**Done:** 11 November 2026, 23:07, after the poses follow-up (the first try turned the turtles the first sheet's way).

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

**Done:** 11 November 2026, 23:20. The raft and the swan want different scales, so the swan's half was packed on its own.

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

**Done:** 11 November 2026, 23:35.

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

### Map scenery Draw Things couldn't paint

Pieces of the map that Draw Things painted wrongly or that are still pixels (`DRAWTHINGS-GRAPHICS.md`, way B).
Each seed is a stretch of the map with everything that isn't ground on white, in the top left of
a square. The style reference is Draw Things' painting of the farm's log cabin, so the pieces
match the rest of the painted map. These aren't sheets of figures: there are no cells, and the
whole picture is one piece of scenery that is cut back into the map's tiles, so everything must
stay exactly where the seed has it.

After saving one, don't pack it with `packframes`. Tell the map session (the one painting with
Draw Things) instead; it cuts the picture into tiles with `maptiles.swift thingpack` and checks
it in the game.

**Timber hall front.** The front of the wooden houses in Tambry, the village the game starts in:
the eaves' row of shingles, the wall of stacked logs with its door, and the side wall at its
right end. Draw Things drew it at an angle, in perspective; the middle of the wall is one tile
repeated eight times, so the logs must run straight and level from end to end. Upload
`art/painted/map/things/raw/cabin-99.png`, then `art/seeds/map/things/timberhall.png`. Save it in
Downloads as `timberhall.png`.

**Done:** 11 November 2026, 23:50, saved in Downloads for the map session to cut into tiles.

```text
The first image is a finished painting of a log cabin for a game map: use it only for the
painting style. The second image is pixel art of the front of a long wooden house on the same
map, seen from above at a slight angle, on white.

Repaint the second image as a painting in exactly the style of the first image. Keep the second
image's framing exactly: the same square picture, the house front in the top left at the same
size, every edge where it is, the white left white. Do not turn it, tilt it, add perspective,
move it or crop it.

From top to bottom it is: a strip of the flat roof's light wooden beams, left as they are; a
narrow row of small overlapping brown wooden shingles along the eave; then the front wall, rows
of round brown logs laid one above another, perfectly straight and level from the left end to
the right end, each row the same all along, with thin dark gaps between them, and a dark wooden
door in its middle where the second image has it, slanting as it does there. At the right end, a
narrow strip of the side wall in pale orange wood, where the second image has it.

No ground, no grass, no shadow, no sky, no other buildings. Plain white everywhere the second
image is white. No text.
```

**Forest edge.** The banks of gnarled roots and grey rocks along the edges of the forests.
Draw Things painted whole standing trees, then spiky starbursts. Upload
`art/painted/map/things/raw/cabin-99.png`, then `art/seeds/map/things/forestedge.png`. Save it in
Downloads as `forestedge.png`.

**Done:** 12 November 2026, 00:05, saved in Downloads for the map session to cut into tiles.

```text
The first image is a finished painting of a log cabin for a game map: use it only for the
painting style. The second image is pixel art of the edge of a forest on the same map, seen from
above at a slight angle, on white: small clumps of gnarled dark tree roots and grey rocks
standing in the grass, in lines along the forest's edge.

Repaint the second image as a painting in exactly the style of the first image. Keep the second
image's framing exactly: the same square picture, every clump in the same place, the same size
and the same shape as in the second image, the white left white. Do not move, enlarge, join or
add clumps.

Each clump is a low tangle of twisted brown and dark grey roots and a few small grey rocks,
leaning the way the clump in the second image leans. No trees, no trunks, no leaves, no
treetops, no starbursts, no grass. The tiny green specks in the second image stay tiny green
specks of grass where they are.

Plain white everywhere the second image is white, with no ground and no shadow. No text.
```

**Cave walls.** The rough grey rock walls of the caves, over their floor, with the black of the
unlit rock round them. Draw Things painted noisy stripes, then a starburst, and the walls' black
cracks broke into lines like a barcode. Upload `art/painted/map/things/raw/cabin-99.png`, then
`art/seeds/map/things/cavewall.png`. Save it in Downloads as `cavewall.png`.

**Done:** 12 November 2026, 06:24, saved in Downloads for the map session to cut into tiles. It added a thin rock rim along the passage's lower edges, where the seed has only jagged specks.

```text
The first image is a finished painting of a log cabin for a game map: use it only for the
painting style. The second image is pixel art of a cave on the same map, seen from above at a
slight angle: a band of rough rock wall along the top of a passage, and the walls down both
sides of a passage leading off it. The passage's floor is white; the solid black round it is
unlit rock.

Repaint the second image as a painting in exactly the style of the first image. Keep the second
image's framing exactly: the same square picture, every wall in the same place, the same size and
the same shape, its jagged edge where it is. Do not move, crop or add anything.

The walls are rough dark blue-grey rock, a jumble of jagged upright stone faces and ridges, lit a
little from the front, with deep black cracks between the stones that are part of the rock, not
lines drawn over it. The cluster of dark round boulders in the passage stays where it is. Keep
the black solid flat black and the white plain white, with no floor painted, no shadow and no
light falling on them. The white strip across the bottom stays white. No text.
```

**Waterfall.** The one waterfall on the map, a narrow frozen fall of blue ice in a dark cleft of
a snowy mountain's grey rock face. Draw Things wasn't tried on it as a picture; the mountain round
it is painted as textures, so only the cleft's two tiles are cut from this. Upload
`art/painted/map/things/raw/cabin-99.png`, then `art/seeds/map/things/waterfall.png`. Save it in
Downloads as `waterfall.png`.

**Done:** 12 November 2026, 06:25, saved in Downloads for the map session to cut into tiles. The snow round the square is softly shaded rather than plain white.

```text
The first image is a finished painting of a log cabin for a game map: use it only for the
painting style. The second image is pixel art of a snowy mountainside on the same map, seen from
above at a slight angle, on white: strokes of blue shadow on snow, a few brown rock ridges, and in
the middle a square of dark grey rock face with a narrow cleft in it, where a waterfall has frozen
into dark blue and black ice.

Repaint the second image as a painting in exactly the style of the first image. Keep the second
image's framing exactly: the same square picture, everything in the same place, the same size and
the same shape. Do not move, crop or add anything.

The square of rock is dark slate-grey stone filling the whole square edge to edge, its sides
straight. The cleft runs from its upper right to its lower left as it does in the second image,
filled with a frozen waterfall: streaks of glossy deep blue and black ice with pale blue glints,
pale blue frost round its foot. The blue strokes round it stay soft blue shadows on snow, the
brown strokes rock ridges. Plain white everywhere the second image is white. No text.
```

**House side.** The sunlit side walls of the stone houses in the towns of the Bay/City/Farms
region: a pale wall of light grey stone with fine streaks, at the right of each house, beside its
slab roof. Only the side's tiles are cut from this; the roof and front are painted already.
Draw Things painted dark stone as cracked asphalt. Upload
`art/painted/map/things/raw/cabin-99.png`, then `art/seeds/map/things/houseside.png`. Save it in
Downloads as `houseside.png`.

**Done:** 12 November 2026, 06:27, saved in Downloads for the map session to cut into tiles. The stone came out warm sandy beige rather than pale grey.

```text
The first image is a finished painting of a log cabin for a game map: use it only for the
painting style. The second image is pixel art of a stone house in a town on the same map, seen
from above at a slight angle, on white: its flat roof of large square stone slabs with a
raised rim, a dark band below the roof's right side, a small wooden trapdoor grating in the
street, and down the right, the house's sunlit side wall.

Repaint the second image as a painting in exactly the style of the first image. Keep the second
image's framing exactly: the same square picture, every edge in the same place, every line of
the slabs' grid where it is, the white left white. Do not turn it, tilt it, add perspective, move
it or crop it.

The roof is pale grey stone slabs with thin dark joints. The sunlit side wall down the right is
pale grey stone in the sun, with fine vertical streaks of weathering, and its row of blocks
along its right edge where the second image has them. The grating is dark wooden slats. Plain
white everywhere the second image is white, with no street, no ground and no shadow. No text.
```

### Not seeded

- **`shape_12_Snake-Salamander`:** the game's table of sprite files (`cfiles` in `fmain2.c`)
  loads it from the same disk blocks as Julian's, so it holds an exact copy of Julian's frames,
  not a snake and a salamander. There is nothing new to seed.
- **Backgrounds, map tiles, the title pictures and the fonts:** these aren't sprites. What of
  them Draw Things can paint, and how, is in `DRAWTHINGS-GRAPHICS.md`; the pieces it
  couldn't are above, under "Map scenery Draw Things couldn't paint".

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
