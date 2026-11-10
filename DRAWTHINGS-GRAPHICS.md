# What Draw Things can paint

Draw Things paints one picture at a time on this Mac. It can't keep a figure the same from one
frame to the next, so it suits anything that doesn't animate: objects, standing figures, whole
pictures, and the scenery of the map. Anything that walks, fights or flaps is for ChatGPT, in
`CHARACTER-PROMPTS.md`.

Each entry below is marked **Done**, **Ready** (the tools exist; only the painting is left),
**Trial** (it needs a small new tool or a check first) or **New work** (the game needs a new way
to draw it first).

## Done

| What | Where it came from | Tools |
| --- | --- | --- |
| The 42 objects lying about the world (frames 8–29, 31, 99, 102, 114) | `shape_3_Objects` | `paintitems.sh`, `packitems.sh` |
| The standing characters: wizard, priest, guards, princess, king, noble, sorceress, bartender, witch, spectre, ghost, ranger, beggar | `shape_13` to `shape_17` | `paintfigures.sh`, `packfigures.sh` |
| The storybook of the opening: the book, the village, the three portraits, the capitals | `page0`, `p1a`–`p3b` | `bookpages.swift`, `paintbook.sh` |
| The status bar: the parchment scroll, the compass stone, the lit compass | `hiscreen` | `statusbar.swift`, `paintbar.sh` |

(The letters of the book and the status bar are set in Mac fonts, not painted.)

## Pictures and sprites still to do

- **The ending picture** (`assets/winpic.png`, 320×200). **Ready.** A couple on horseback under
  a tree, silhouetted against a pink and violet sunset sky with stars, a castle on the right, and
  the words "And they lived… …Happily Ever After!" The game loads it through `unpack_png`, so a
  painting saved as `assets/hires/winpic.png` (1280×800) is drawn in its place, as the book pages
  are. Paint it without the words and set them in Apple Chancery, as `bookpages.swift` does.
  Check that its fade-in still looks right.
- **The raft** (`shape_4_Raft`, 2 frames of 32×32). **Ready.** It doesn't animate, so it can be
  painted like the objects, rather than with the swan on ChatGPT. Its two frames (empty and with
  a brother aboard) would need checking against the game first.
- **The dragon** (`shape_10_Dragon`, 5 frames of 48×40). **Trial.** It stays in its cave and
  only turns its head and breathes fire, so each frame could be painted on its own, like the
  standing characters. Frames that follow each other may not match; if they don't, it stays on
  ChatGPT.
- **The parchment scrap** (objects frame 20, top half). Draw Things kept copying its pixel
  pattern; it's on ChatGPT now.
- Not for Draw Things: the brothers, the weapons, the enemies, the turtle, the swan and the giant
  bird all animate.

## The map

The world is built from **tiles**, each 16×32 pixels (shown 16 wide by 32 tall, so it looks
square). There are 17 sets of 64 tiles, **1,088 tiles** in all, in `assets/image_NNN.png`. (Each
file is 16×8192, but only its first 64 tiles, the top 2048 rows, belong to it; the rest is
whatever was left in memory when it was saved.) Each region loads four sets (`file_index` in
`fmain.c`); `sector_*.bin` and `map_*.bin` say which tile goes where, and `terrain_*.bin` says
what each tile is to walk on.

| Set | Regions | What's in it (roughly) |
| --- | --- | --- |
| 320 | every outdoor region | grass, long grass, a cobbled road, rivers and lakes with sandy banks, a standing stone, a boulder, a shrub, steps down |
| 360 | Witch Woods, Swamp, Plains and Rocks | grey stone walls and towers, wooden doors, timber and shingle roofs, a stone bridge |
| 400 | Witch Woods, Plains and Rocks | forest: tree canopy, trunks, roots, grey rocks |
| 440 | Witch Woods, Plains and Rocks | dark stone and brick ruins, cobbles, scattered bones |
| 480 | Snowy Region, Desert | sandstone houses and walls; blue crystal walls and roofs |
| 520 | Snowy, Swamp, Desert, Volcanic | dark swamp grass, snow patches, sand with shrubs and cacti, dark boulders, a waterfall |
| 560 | Snowy, Swamp | snowy mountains and ice cliffs, a pine tree |
| 600 | Desert, Volcanic | dark grey mountains and cliffs, boulder fields, sand with rocks |
| 640 | Volcanic | dark stone walls, lava flows and pools |
| 200 | Bay/City/Farms, Forest | brown mountains and cliffs, grass, a wooden bridge |
| 240 | Bay/City/Farms, Forest | farmland: crop rows, hedges, dirt paths, fences and gates, a well, a jetty |
| 280 | Bay/City/Farms, Forest | grey stone town: walls, round towers, cobbles, stairs, an archway |
| 680 | inside buildings, dungeons | dark stone walls, stairs, doors, wooden floors and walls, a table, a fireplace |
| 720 | inside buildings | rugs, chests, a throne, a bed, carpet, shelves, a blue pool |
| 760 | dungeons and caves | cave walls and floors, rock, crystals |
| 800 | inside buildings, dungeons | wood panelling, tiled and green marble floors, carpets, a bed, chairs |
| 840 | inside buildings, dungeons | sandstone blocks, a window, fire, blue crystal walls, a starry void, water |

### Why the map is new work

Painting the objects only meant swapping one picture for another. The map is harder in five
ways, and the first needs code before anything painted can be seen:

1. **The game has no way to draw painted tiles yet.** It copies tiles into an 8-bit map and
   smooths the whole map with the xBR filter. Painted tiles need a painted layer under the
   sprites, drawn from the same tile numbers at 8× (128×256 a tile), as `hires.c` does for the
   pages.
2. **Day and night.** The game darkens and tints the palette as the day goes, and changes one
   colour per region. A painted layer has to be darkened and tinted to match, as
   `hires_page_fade` does for the book.
3. **Walking behind things.** A 1-bit mask for each tile (`shadow_mem`) hides a figure behind
   tree tops, walls and roofs. A painted tree or wall has to keep to its tile's mask, or a head
   shows through the leaves.
4. **What you can walk on doesn't change.** A painted wall or river bank must stay where the
   original edge is.
5. **Seams.** The big one. Tiles sit next to each other in many combinations (a bank beside
   grass beside a road), so a tile painted on its own won't join its neighbours.

### Three ways to paint it

- **A. Painted ground textures.** Most tiles are ground: grass, long grass, dirt, road, cobbles,
  sand, snow, swamp, water, lava, cave floor, wooden floor, stone floor, carpet. Draw Things paints
  each one as a large seamless texture (about 30 in all), and a new tool rebuilds each tile by
  filling each of its pixels from the texture of its kind, at the tile's place in the world, so
  neighbouring tiles continue each other, with soft edges where one kind meets another. Draw
  Things never sees a tile. **Best for the ground; the place to start.**
- **B. Whole things made of tiles.** A house, a tower, a tree, a bed or a well is several tiles.
  A tool lays the tiles out as the thing appears on the map, Draw Things paints that picture
  keeping its layout, and the tool cuts the painting back into tiles. Works where those tiles are
  used only in that thing; a tile used in two different things gets one of the paintings.
- **C. Small things on plain ground.** A standing stone, a boulder, a shrub, a cactus, a chest, a
  rug, a skull: painted alone, as the objects were, and laid on the painted ground of A.

A first trial would be one region (Bay/City/Farms: sets 320, 200, 240 and 280), after the code in
point 1.

### By kind

| Kind | Sets | Way |
| --- | --- | --- |
| **Ground cover:** grass, long grass, swamp grass, snow, sand, crop fields | 320, 520, 240, 560 | A |
| **Paths and roads:** dirt paths, the cobbled road, town cobbles | 320, 240, 280, 440 | A, with the edges from the tiles |
| **Water:** rivers, lakes, banks, the sea, the waterfall, pools | 320, 520, 720, 840 | A; the waterfall B |
| **Lava** | 640 | A |
| **Trees and forest:** canopy, trunks, the pine, shrubs, hedges | 400, 560, 320, 240 | B for the forest's edges, C for lone trees and shrubs |
| **Stones and rocks:** standing stones, boulders, boulder fields | 320, 400, 520, 600 | C; boulder fields A |
| **Mountains and cliffs:** brown, grey and snowy | 200, 600, 560 | B |
| **Building exteriors:** stone walls, towers, roofs, doors, bridges, sandstone and crystal buildings, ruins | 360, 280, 480, 440, 640 | B |
| **Farm things:** fences, gates, the well, the jetty | 240 | B or C |
| **Interiors, walls and floors:** stone, wood panelling, sandstone, marble, tiled floors | 680, 800, 840 | A for floors, B for walls |
| **Interiors, furnishings:** tables, beds, chairs, chests, rugs, the throne, shelves, the fireplace | 680, 720, 800 | C |
| **Caves and dungeons:** cave walls and floors, crystals, the starry void | 760, 840 | A for floors, B for walls |
