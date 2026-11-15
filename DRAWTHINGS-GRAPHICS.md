# What Draw Things can paint

Draw Things paints one picture at a time on this Mac. It can't keep a figure the same from one
frame to the next, so it suits anything that doesn't animate: objects, standing figures, whole
pictures, and the scenery of the map. Anything that walks, fights or flaps is for ChatGPT, in
`CHARACTER-PROMPTS.md`.

**Done** lists what's painted and in the game; the rest is what's left. The map is painted
throughout: **By kind**, at the end, says how each part was done and what stays as pixels. The
e2e script `ground` pins it in eight places; after a change to the map's painting that is
meant, look at them and record it anew (`tests/e2e.sh --record ground`).

## Done

| What | Where it came from | Tools |
| --- | --- | --- |
| The 42 objects lying about the world (frames 8–29, 31, 99, 102, 114). The parchment scrap (frame 20, top half) copied its pixels into the painting until its seed was blurred (`art/seeds/objects/single/scrap-soft.png`) and the prompt asked for one scrap and no pixel pattern: `raw/scrap-soft2024.png` | `shape_3_Objects` | `paintitems.sh`, `packitems.sh` |
| The standing characters: wizard, priest, guards, princess, king, noble, sorceress, bartender, witch, spectre, ghost, ranger, beggar | `shape_13` to `shape_17` | `paintfigures.sh`, `packfigures.sh` |
| The storybook of the opening: the book, the village, the three portraits, the capitals | `page0`, `p1a`–`p3b` | `bookpages.swift`, `paintbook.sh` |
| The status bar: the parchment scroll, the compass stone, the lit compass | `hiscreen` | `statusbar.swift`, `paintbar.sh` |
| The ending picture, its words set in Apple Chancery; the painting follows the sky as the game darkens it (`follows_palette` in `hires.c`). `./fta -ending` plays it at once | `winpic` | `ending.swift` |
| The magic bolt's burst (objects frame 88): a swirl of blue fire, white in the middle. Its seed is `art/seeds/objects/single/burst.png` (`itemseed.c`, zoom 5 on 128, enlarged to 512); painted with seed 1987 (`art/painted/objects/raw/burst-1987.png`) and packed with `packframes.c --glow` (seed zoom 5, gutter 24), not `packitems.sh`, which adds a ground shadow and cuts out white | `shape_3_Objects` | `drawthings.py`, `packframes.c` |
| The witch's beam (`witch_fx`, `fmain2.c`): in the 1987 game a wedge of inverted colours, 10 to 100 pixels out from her and 11 degrees wide, sweeping round her; painted, pale sickly green witch-light laid over the map and turned to the beam's direction. Its seed is drawn from that geometry (`art/seeds/effects/witch-beam.png`, `beamseed.swift`: 1024 square on black, 9.6 px to an original pixel); painted with seeds 1987 (a smooth wavy glow) and 99 (curling wisps), which the game alternates so it flickers (`art/painted/effects/witch-beam-1.png`, `-2.png`). Packed at the map's scale, 4 px to an original pixel: 400 x 120, the witch at (0, 60), black see-through with each pixel's brightest channel as its opacity, anything well off the wedge and the last 12 pixels of its far end faded out (`preview-witch-beam.png`, over the grass). Not `packframes.c --glow`, which cuts figures out of white and fits them to an original frame the beam doesn't have | `witchpoints` | `drawthings.py`, `beamseed.swift`, `packbeam.swift` |
| The raft, and the swan's resting frame | `shape_4_Raft` | `paintmounts.sh` |
| The dragon: frames 0–2 (it only moves its head a pixel or two) share one painting; falling and dead are their own | `shape_10_Dragon` | `paintdragon.sh` |
| The map's ground, way A below: outdoors grass, long grass, water, river sand, crop fields, dirt paths, the cobbled road, the towns' building shadows, snow, the swamp, desert sand, the grey stony wastes and lava; indoors the wooden plank floors, the cave floors, green and blue marble and sandstone. Painted under the map (off with `./fta -pixelmap`) | tile sets 320, 200, 240, 280, 360, 480, 520, 560, 600, 640, 680, 720, 760, 800 | `paintmap.c`, `paintmap.sh`, `maptiles.swift`, `mapkinds.txt` |
| Small things on plain ground, way C below: the standing stone, a boulder, a shrub, the desert's cacti and its patches of cacti on sand and grass, the graveyard's headstones, a rock and a fir in the snow, the caves' boulders, drawn over the painted ground | tile sets 320, 520, 560, 240, 760 | `painttiles.sh`, `tilethings.txt`, `maptiles.swift tileseed` and `tilepack`, `paintmap.c` |
| A whole thing made of tiles, way B below: the stone keep (three in Bay/City/Farms), its towers on the town walls too; the walls of Azal, the hidden desert city; with way A, the keeps' and the towns' slab roofs, their streets' setts and their houses' slate fronts, and the log cabin's shingle roof | tile sets 280, 360, 480, 240 | `paintthings.sh`, `things.txt`, `maptiles.swift thingseed` and `thingpack` |

(The letters of the book and the status bar are set in Mac fonts, not painted.)

## Pictures and sprites still to do

- Not for Draw Things: the brothers, the weapons, the other enemies, the turtle, the swan (flying) and
  the giant bird all animate.

The raft and the dragon are checked in the game (`art/painted/mounts/preview-raft-game.png`, with
Julian on it at the lake's shore; `art/painted/enemies/preview-dragon-game.png`, on its rock in its
lair, breathing its blue fire). The tip of the dragon's right wing is cut off in steps where the
cave's black void is drawn over it, as the map's tiles hide any figure behind them. The map's
ground is checked in the game in every outdoor region it covers: Tambry by day and at night, the
river and fields south of it, the desert, the Plain of Grief and its lava, the great Bog and the
Mountains of Frost; indoors in the friendly inn by Tambry, the troll cave and a sandstone-floored house in Tambry. Green and blue marble are checked only in their previews (`preview-greenmarble.png`, `preview-bluemarble.png`): the main castle's hall and the void past the stargate are slow to reach.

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
ways. For the ground (way A), the first two are now solved in `paintmap.c`, and the last three
don't arise, since only ground is painted and the tiles' edges stay where they are:

1. **The game had no way to draw painted tiles** (solved for the ground). It copies tiles into an 8-bit map and
   smooths the whole map with the xBR filter. Painted tiles need a painted layer under the
   sprites, drawn from the same tile numbers, as `hires.c` does for the pages.
2. **Day and night** (solved for the ground). The game darkens and tints the palette as the day goes, and changes one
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
  Things never sees a tile. **Working for the outdoor ground; see below.**
- **B. Whole things made of tiles.** A house, a tower, a tree, a bed or a well is several tiles.
  A tool lays the tiles out as the thing appears on the map, Draw Things paints that picture
  keeping its layout, and the tool cuts the painting back into tiles. Works where those tiles are
  used only in that thing; a tile used in two different things gets one of the paintings.
- **C. Small things on plain ground.** A standing stone, a boulder, a shrub, a cactus, a chest, a
  rug, a skull: painted alone, as the objects were, and laid on the painted ground of A.

### Way A in the game

- **Kinds:** `paintmap.c` keeps up to 48 kinds (`MAX_KINDS`) and silently leaves out any past
  that. It was 24 when the list reached 31, so the game drew none of the last seven (lava, the
  plank floors and their shadows, the cave floor, the marbles and sandstone) though the previews,
  which have no such limit, showed them. Checked in the game since: a Tambry house's plank floor
  (the 26th kind) is painted (`preview-planks-game.png`).
- **On by default:** the game draws the painted ground (`paintmap.c`); `./fta -pixelmap` draws
  the map as the original did (`-paintedmap`, once needed to turn it on, is still accepted). Each frame, every map pixel that still shows its tile's own pixel, and whose
  colour is ground in `assets/hires/map/kinds.txt`, is drawn from that kind's texture at its place
  in the world, blended where kinds meet. Anything else (walls, roofs, trees, and every figure,
  object or effect drawn over the tiles) stays as the game draws it, so walking behind things and
  what you can walk on don't change.
- **Day and night:** the painted ground fades as `fade_page` fades the game's colours
  (`paintmap_fade`), including the green it adds to blue at night, so it darkens to the same
  blue-green as everything else.
- **Indoors** the same: `paintmap.c` paints regions 8 and 9 too. The indoor greens are marked
  `keep` in `mapkinds.txt`, so the green-tiled floors (the swamp shack's, say) aren't painted as
  grass.
- **Kinds:** `utility/sprites/mapkinds.txt` sorts colours into kinds of ground, by tile set and,
  where a colour means two things, by tile. A kind written `a>b` is drawn with b's texture, as
  much darker as its colour is: the town's building shadows are `shadow>grass`, darker felt.
  A kind written `a^b` isn't ground: its pixels stay the game's own, crisp, with b's cracks and
  grain over them (`paint_grain` in `paintmap.c`), and where their hue is far from b's, up to half
  of it goes over to b's. The mountains' shadow faces and streaks (sets 200 and 600) are
  `rockshade^rock` and `greyshade^greyrock` and the like; indoors, what's left of the grey stone
  (trim, stairs, pillars) is `stonework^greyrock` and the wood that isn't floor (log walls,
  counters, tables) `woodwork^boards`, near enough the boards' hue to keep its own, so it still
  meets the painted tiles drawn against it. `maptiles.swift`'s preview draws these as they are.
- **Painting a texture:** `paintmap.sh` paints each kind once at 1024×1024 (about ten to thirteen
  minutes each), from a seed of that ground (copied), or from a flat colour with `plain`, `soft`
  or `felt` so Draw Things invents it rather than copying the pixels' pattern. The seed comes from
  the region given, so each kind is painted with a region it's in (snow 0, swamp 2, desert 4,
  stones and lava 6, planks 8, cave floor 9, the rest 5). Regions 8 (buildings) and 9 (caves and
  dungeons) are the indoor ones: each is the whole of its map, not half of one. `maptiles.swift seamless` cross-fades each painting's edges into
  each other, so it joins itself with no seam line; a busy texture gets a narrow band, since a
  wide one shows as a blur. `maptiles.swift tiles` counts which tiles a region uses most, which
  tells the open ground (the snowfield, say) from the mountains drawn in the same colours, and
  `tileat` lists the tiles in an area. The `plain`, `soft` and `felt` seeds are one flat colour,
  the average of that ground.
- **The textures in use** (`art/painted/map/`, copied to `assets/hires/map/`):

  | Kind | How it was made |
  | --- | --- |
  | grass | `felt`: green wool felt, made a muted green with its grain stronger. Copied grass and `plain` grass came out as squiggles, `soft` grass looked too painterly |
  | long grass | copied blades, laid over the grass (`maptiles.swift underlay`) so the gaps between them show short grass rather than black |
  | water | `plain`, calmed (`maptiles.swift calm`) so its swirls and glints stay faint. Copied water came out as big circular ripples |
  | road | copied cobbles, shrunk to half and tiled (`maptiles.swift shrink`) so they suit the houses |
  | sand, field, path | copied |
  | snow | copied drifts (set 560's snowfield tiles 55–59 and set 520's snow patches). The snowy mountains' faces (560:0-54) are snow too, their light blue shading (77bbff) as `snowshade>snow`, a grey-blue; their dark grey rock (444455) is `greyrock`, as on the grey mountains; their deep blue shadows stay as they are (`preview-snowmountains.png`) |
  | desert | copied, calmed into the tiles' sand colour so its big dunes stay soft |
  | stones | copied, a narrow seamless band, moved to the tiles' dark blue-grey. The boulders at the boulder fields' edges (520:45-54, 56-63; 600:60-63), on sand and grass, are stones too, so a field is one painted field to its edge (`preview-boulders.png`) |
  | swamp | `felt`, in the mud's near-black. The copied swamp came out glossy, with squiggly highlights |
  | lava | copied, calmed redder so it reads as molten. The first painting gave its crust a bright blue (`raw/lava-blue-crust-1987.png`); the second asked for black cooled rock |
  | shadows | `shadow>grass` in sets 280, 360 and 480, and the swamp's dark grass in set 520 |
  | planks | `plain`: long diagonal planks of warm orange-brown wood, as the tiles have them. Only the floor tiles (680:46–49, 60, 61; 800:43–45; 720:4–5), since the same browns make the walls, stairs and furniture; the walls' shadows on them are `shadow>planks`. The tables' tiles (680:57–59) draw their tops in the floor's colours, so they're left as they were: each table stands on a patch of the old hatched floor, like a rug |
  | cave floor | `felt`, made the floor's dark grey with its grain stronger. `plain` gave a swirling starfield, then big cartoon boulders with outlines |
  | green marble, blue marble, sandstone | `plain`, calmed hard into the tiles' colours: the marbles came out with glowing lightning veins and glare, the sandstone with big slab seams. These floors are tiled designs, so only their fill colours are painted (green marble 007700 and 00bb00, blue marble 3377ff and 0000dd, sandstone ffcc77 and eeaa55): each tile's grid lines, veins, sparkles and flecks stay as they were. The grey slab tiles (680:38, 720:15, 800:25) turned out to be the blocks the walls are built of, so they stay as they are; their painting is kept in `raw/greystone-plain-1987.png` |
  | carpet (the red carpets, 720:18-19 and 800:42) | `plain`, a texture of its own rather than the tiles' pattern of rings and squares: deep red wool with small gold rings in rows, in the carpets' colours, joined with a narrow band (48) since a wide one doubled the rings (`preview-carpet.png`). Repainting the tiles' own pattern at lower strength doesn't work: Qwen Image Edit at 0.5-0.7, and Flux Schnell at 0.5-0.7 asked for by name in the request, both gave back the pixel squares barely softened (`raw/tried/`). The first texture, rings and squares asked for, came out blocky and yellow (`raw/carpet-plain-1987.png`). The green rooms' dark band under their north walls (800:16-19's 004400, not 800:41 as once noted) is `shadow>greenmarble`, darker marble |
  | stars, red marble (the void past the stargate, 840:25-28 and 840:30) | `plain`, each a texture of its own (`preview-void.png`). The starry sky's black and dim dots are deep space with a faint blue haze and sparse tiny stars; its bright stars (0000dd and lighter) stay as pixels on it. Asked for a black sky with many stars, Draw Things painted an even grid of white dots like static (`raw/stars-plain-1987.png`). The red squares' fill is red marble, calmed into their red-orange (e63300), their grid lines kept as the green marble's are |
  | blue brick, and the pools (the crystal palace's floor, 840:49, 51-53, 62, 63; the sandstone rooms' pools, 840:11-12) | the bricks `plain`, a texture of their own: glossy deep blue glazed bricks, calmed into their blue (1530c0) and joined with a narrow band (48); their highlights (77bbff, bbddff) go with them, else they showed as white specks. The light wall tops and the tiles half wall, half brick (840:55-57) stay as pixels. The pools are the painted water inside their stone rims, darker than their flat light blue (`preview-bluebrick.png`) |
  | dungeon wall (the dungeons' field of nested squares, 680:1, their commonest tile) | `plain`, a pattern of its own: dark slate carved blocks with fine cracks, calmed into their slate (2c2c3a), joined with a narrow band (48) (`preview-dungeon.png`). Their nested squares had been lost under the slabs' texture (`preview-dungeon-tried.png`); here they're replaced on purpose. The light band along each room's top (680:5) is the same stone in its light grey (`dungeonlit`, made by `paintmap.sh` from the texture, calmed to 7a7a8a), and the striped wall faces (680:3) the same stone as the floor; their black is left out, being the void's edge. Borrowing the texture (`dungeonlit>dungeonwall`) made the band white, since a borrowed kind is lightened by the ratio of the two colours. The slanted corners and the edge tiles half black void (680:2, 6, 7, 19) stay as pixels |
  | wall face (the indoor walls' dark brick faces, 222233 and their lines 333333 in sets 720 and 800) | the city houses' fronts (`housefront`): dark stone bricks in courses seen on an upright wall. They had been `dungeonwall`, the dungeons' wall tops, which on an upright wall looked down on from above, like paving. The torch's and banner's leftover pixels (720:0-1) are wall face too, and the tapestry, shelves and doors were cut again so it shows behind them |
  | slabs (the grey roofs of sets 280 and 360) | `plain`, calmed into the grey of the keep's painting (898c88): only the slabs' fill (888899 in the roof tiles 280:5-9, 16, 19, 26, 28, 32, 50, 59 and 360:26, 28, 29, 31-33, 35-38: the halls' roofs and the stone bridge's deck), the grid lines kept. Since then every 888899 in sets 280 and 360 (the walls' tops and the flagstones too), and indoors in sets 720 and 800 (the grey blocks the walls are built of) and 680:33-38, 51-53; the blocks' highlights and edges kept (`preview-indoorwalls.png`) |
  | bricks (the dark brick faces of set 280's walls, and the dark ruins and fortress of sets 440 and 640) | no painting of its own: `bricks>slabs`, the slabs' texture as much darker as the bricks' fill (333333) is, their mortar lines kept. A painting of dark stone came out as cracked asphalt with bright edges (`raw/bricks-plain-1987.png`). The light streaked faces of the houses' sunlit sides stay as they are: most are in tiles with the street's cobbles (280:18). The houses' dark fronts (280:0, 1, 3, 16, 17 and 360:0, 1, 9, 16, 25) were first kept as pixels: they're dithered stone, not bricks, and with only the 333333 dots textured they looked blotchy in the game. Now both their colours (333333 and 222233) are the dungeon wall's slate blocks, which fill the fronts evenly (`things/preview-houses.png`); 280:2, the shadow beside a front, was slate too until left out. Indoors, sets 720 and 800 have the same `bricks>slabs` for their 333333 brick faces, and set 720's dark brick rooms (222233) are the dungeon wall's slate, which keeps their blue; `bricks>slabs` made them a flat grey. The pale streaked wall faces indoors (bbbbcc), textured as the slabs lightened, blurred into the blocks beside them and lost their slant, so they stay as pixels, as the houses' sunlit sides do |
  | shingles (the log cabin's roof, 240:2-5, which a first rule had painted as cobbled road) | `copy`, as wooden shingles: a thatch was tried first, before the game's "Julian came to a log cabin" said what it is |
  | boards (the flat wooden roofs of set 360's timber halls, 360:48-55) | `plain`, calmed into the boards' tan (ddbb88): only their fill, the beams kept. The halls' log fronts stay as they are |
  | paving (the desert towns' square paving, 480:12, 13) | `plain`, calmed into the paving's orange-tan (eeaa55), the grid kept. The indoor sandstone, tinted darker (`paving>sandstone`), came out a dull grey-brown |
  | clay (the desert houses' roofs of small diamond tiles, 480:26, 28-31) | `plain`, calmed into their red-brown (994411): only the diamonds' fill, their lines and glints kept. The houses' rounded walls as sandstone (eeaa55) and their shaded faces as darker sandstone (`adobeshade>sandstone`, 663311) barely showed on the light faces and turned the shaded ones grey-olive, so they stay as they are; they're painted whole instead (way B, `deserttown`) |
  | setts (the towns' streets of small grey squares, 280:10-12, 14 and 360:14, 20, 21, 27) | `plain`, a texture of its own: small square grey granite setts in rows, calmed into the streets' blue-grey (7a7a8b) and joined with a narrow band (48); all three of the grid's colours (444455, 888899, bbbbcc) go, so the setts replace the grid. Under the houses' shadows (222233 in 280:2, 10-12, 19 and 360:19-21, 24, 27; and 444455 in 280:2 and 360:24) `settsshade>setts`, the setts darker; a thin strip at a shadow's edge stays as pixels, since there 444455 is the house's edge as well (`things/preview-houses.png`) |
  | doors (the houses' wooden doors, 280:0, 1 and 360:0, 1) | no painting of their own: the plank floor's texture made darker by `paintmap.sh` (`door.png`, calmed to 5a2a12), on their brown (552211, 663311); their black bars kept (`preview-door-game.png`). Borrowed as `door>planks` they came out pale yellow in the game: a borrowed kind is tinted by its colour against its texture's kind in the same tile set, and the towns' sets have no planks. The timber halls' log fronts (360:44, 47, 53, 61, 62) were tried as a texture of stacked logs (`raw/tried/logs-plain-1987.png`, painted upright and turned): the logs lay right, but the eave strip along each front's top, in the same colours, was lost under them, and the door's two tiles left a pixel column in the middle (`preview-logs-tried.png`), so they stay as pixels. Their eaves (the lighter brown 994411 in the front tiles) as the log cabin's shingles came out as bright orange blobs in a black lattice; their side walls (360:45, 46, 52) as upright planks (`raw/tried/woodside-plain-1987.png`) lost their stripes for one wide board with a big knot, blurred into the grass in the game (`preview-timberside-tried.png`, Tambry before and after). Both stay as pixels |
  | rubble (round the ruins of set 440) | no painting of its own: the road's cobbles (994411, 552211, ff8822); in the walls' shadows `rubbleshade>road`, the cobbles as much darker as the shaded rubble is, in the tiles with no lit rubble (440:4, 9, 14, 15, 17, 18, 21, 25, 31, 34, 38, 39, 41) |
  | canopy (the forest's treetops, set 400) | `copy` of the Witch Woods' canopy, as rounded leafy treetops: its dark greens and the black between them in every set 400 tile, and its middle green (007700) only in the canopy tiles 400:28-30, since round the forest's edges that green is the grass. The banks of roots and rocks at the forest's edges stay as they are |
  | rock (the brown mountains, set 200) | `plain`, calmed into the sunlit faces' orange-brown (bb6633): the sunlit faces, and the faces turned away (663311) as `rockside>rock`, the same rock as much darker; their light streaks kept. The dark faces in shadow (222233) stay as they are: tinted as rock they came out mid-brown and the mountains lost their shape (`preview-mountains.png`) |

- **Offline:** `maptiles.swift preview` draws any part of the map with the painted ground
  (`art/painted/map/preview-river.png`, `preview-snow.png`, `preview-desert.png`,
  `preview-stones.png`, `preview-lava.png`, `preview-swamp.png`, `preview-planks.png`,
  `preview-cave.png`, `preview-greenmarble.png`, `preview-bluemarble.png`, `preview-sandstone.png`, and the buildings and forest:
  `preview-stonehall.png`, `preview-timberhall.png`, `preview-deserttown.png`, `preview-ruins.png`,
  `preview-fortress.png`, `preview-forest.png`, `preview-boulders.png`, `preview-bridge.png`, `preview-mountains.png`, `preview-snowmountains.png`); `overview`, `colours`,
  `tiles` and `tileat` help sort new regions.
- **Next:**
  - Not needed: the towns' cobbles (sets 280, 440). Set 280's commonest tiles are flagstones
    and battlement tops, and 440's cobbles are rare.
- **Fixed in the farmland (240):** its crop-field rules took the brown of the log cabin's walls
  and the green speckles of the grass round the fences, which came out as crop rows; they now
  apply to the crop tiles only (17-25, 29-32, 34-36). The dithered shadows of the fences and the
  graveyard's headstones and railings are shadow on the grass.

### Way C in the game

- **Painted tiles:** a tile with a painting in `assets/hires/map/tiles/<set>-<tile>.png` (64 × 128,
  four to a game pixel) has every pixel that still shows it drawn from that painting, over the
  painted ground, so figures in front still hide it and night fades it like the ground. All of
  such a tile has painted ground under it, so where the painting is see-through the ground
  carries on: where the tile isn't ground, the kind of the ground nearest it in the tile, so a
  patch of cacti on sand and grass keeps the line between the two. The same will do for way B: a painting cut into several tiles.
- **Painting one:** `painttiles.sh` paints each thing in `utility/sprites/tilethings.txt`. The
  seed (`maptiles.swift tileseed`) is the tile's pixels that aren't ground, on white, enlarged and
  softened; a group of fewer than four touching pixels is a fleck in the grass, not the thing.
  Draw Things is asked for the thing alone, with no shadow and no ground round it.
  `maptiles.swift tilepack` cuts the painting back: its non-white part, near where the tile isn't
  ground (that outline grown by two game pixels, since the painting drifts a little), and a soft
  shadow of its shape down and to the left, as the game's shadows fall, in see-through black,
  fading out before the tile's edges (cut off there, it showed as squares round each thing).
- **Seeds:** each thing's painting varies a lot with the seed: the same prompt gave a standing
  stone on a grass tuft, on a dirt base, and clean. The last field of `tilethings.txt` is the seed
  in use, and the other paintings are kept in `art/painted/map/tiles/raw/`. Paintings with their
  own shadows came out as grey slabs on the grass, and ones with their own ground as patches, so
  both are asked away. Look at where a tile is used before writing its prompt: 240:46 looked like
  a rock and is a headstone in rows in the graveyard.
- **Checked:** the standing stone and a shrub by the road south of Tambry, and the graveyard's
  headstones (the dark dither under each is its shadow, now shadow on the grass), in the game;
  the cacti, the patches of cacti and the fir in the snow in their previews
  (`art/painted/map/tiles/preview-cacti.png`, `preview-patches.png`, `preview-snow.png`,
  `preview-stone.png`, `preview-graveyard.png`). `maptiles.swift preview` draws painted tiles too.
- **Left as they are:** the painted patches of cacti are sparser than the pixel thickets, and
  520:44's two little cacti stand on small rings of sand, on grass.
- **The caves' boulders** (760:34, 35, seed 7, in the game `preview-caveboulders-game.png`):
  matte charcoal-grey rocks. Asked only for grey boulders (seed 1987), Draw Things painted
  glossy blue bubbles (`raw/tried/760-34-1987.png`, `-35-`); asked for dull dry stone, not shiny
  and not blue, they came out right. The larger pile meets its tile's edge in a straight line, as
  the pixel one does. The caves' blue crystals (760:43, `raw/tried/760-43-1987.png`) painted as a
  lone blob while the crystals in the tiles beside it stayed pixels, so they're left as they are.
- **Next:** the other sets have no more lone things on plain ground. The farm's fences, the well
  and the barn, the forest, and the boulder fields (520:45-63, 600:60-63, whose boulders cross
  the tiles' edges) are all several tiles each, for way B.

### Way B in the game

- **Painting one:** `paintthings.sh` paints each thing in `utility/sprites/things.txt`: an area of
  the map where it stands. The seed (`maptiles.swift thingseed`) is the area's pixels that aren't
  ground, on white, as big as fits in 1024 x 1024. `maptiles.swift thingpack` cuts the painting
  back into the area's tiles, each where it is first used, the painting where the tile isn't
  ground and see-through elsewhere, then the game draws them as it does way C's (no shadow is
  added: buildings draw their own). A tile with only a sprinkling of such pixels (speckles at the
  edge of the grass) is left out, since its painting would show wherever that tile is used.
- **Tiles shared with other things:** a tile's painting shows everywhere the tile is used. Before
  painting a thing, compare each tile's uses in it with its uses in the region
  (`maptiles.swift tiles`): the keep's towers and corners are used only in the three keeps and
  in a few towers on the town walls, but the roof's slabs (280:26, 649 times), its top edge
  (280:28), the side strip (280:14) and the brick wall (280:31) are in every stone building, and
  painted from the keep they made the graveyard's crypt a patchwork. Those are left out
  (`-set-tile` in `things.txt`); the slabs' grey fill is a texture instead (way A, `slabs`, in
  the grey of the keep's painting), with their grid lines kept, on every building.
- **Seams:** where a painted piece meets tiles still drawn as pixels, the painting's shading
  shows: the towers on the town walls had darker blocks where they met the wall's bricks. With
  the bricks a texture (way A), their fill is ground to `thingpack`, so the keep's cut leaves it
  out and the texture carries on under the towers' pieces: the seam went.
- **Checked:** the keep in its preview (`art/painted/map/things/preview-keep.png`), with the
  crypt and the town wall's towers; the log cabin's roof in the game.
- **Set 280 so far:** the walled city in Bay/City/Farms (`art/painted/map/things/preview-city.png`):
  the castle's and the houses' slab roofs and the walls' bricks are textures, the towers are the
  keep's. Since then the streets are setts and the houses' fronts slate (way A), their doors the
  planks darkened (way A) and their sunlit sides painted by ChatGPT (way B, below). `preview-houses.png` shows houses close up, original and
  painted. The setts, the slate fronts and the indoor walls are checked in the game: the city of
  Marheim, a small keep in the Witch Woods (`preview-keep-game.png`) and King Mar's castle.
- **Azal**, the hidden desert city (set 480, `things.txt` deserttown, `preview-azal.png`; in the
  game `preview-azal-game.png`): its rounded sandstone walls, their shaded faces and doors,
  painted whole from a part of the city 22 x 9 tiles. The first cut took in the paving (480:10-13)
  and the clay roofs (480:26, 28-31), which are way A's: the paving's grid became large slabs and
  the roofs a pale lattice, so those tiles are left out. The city is on the map only once Julian
  has five gold statues (`fmain.c`), so seeing it in the game took a scratch build that gives
  him them.
- **The timber halls' log fronts** (set 360) were tried as a thing too
  (`raw/tried/timberhall-1987.png`): Draw Things painted a fine log wall, but at an angle, in
  perspective, and its middle tile (360:44, eight times along each front) cut from one place of
  it made a sawtooth of log ends. ChatGPT painted them instead (prompt in `CHARACTER-PROMPTS.md`,
  `raw/timberhall-gpt.png`, `things.txt` timberhall): straight level logs, the slanting door, the
  eave's shingles and the side strip, all where the seed has them. Cut without the roof's boards
  (360:48, 51, 54, which are way A with their beams kept), its seven tiles join along the front
  with no seam. Checked in the game at a hall in Tambry (`preview-timberhall-front.png`,
  `preview-timberhall-game.png`).
- **The crystal palace** in the Snowy Region (set 480, `things.txt` crystal,
  `art/painted/map/things/preview-crystal.png`): the first painting (`raw/crystal-house-1987.png`)
  ignored the layout and drew a little crystal house with stone steps, which the prompt had
  mentioned; the second (seed 99, asking for the cross-shaped palace and no house or stairs) keeps
  the shape, its studded roofs and its spikes, a paler ice blue than the pixels' deep blue. The
  door at the front is lost among the spikes.
- **The red rug** indoors (800:46, 47, `things.txt` rug, `preview-rug.png`): the first painting
  (`raw/rug-tilted-1987.png`) drew a smaller rug tilted in perspective with a fringe; the second
  (seed 99, a flat rectangle seen from straight above) fills the pixel rug's shape.
- **The log cabins** in Bay/City/Farms (six alike, `things.txt` cabin, `preview-cabin.png`): the
  palisade of pointed stakes round the yard and the cabin's front wall of round logs with its
  doorway, painted whole round the shingle roof (way A). The stakes stand a little sparser than
  the pixels' and the left side repeats one piece; the yard's and the walls' shadows stay shadow
  on the grass.
- **The graveyard's railing** (240:48-54, the only railing on the map, `preview-railing.png`):
  painted as a whole graveyard (`raw/railing-diorama-99.png`), Draw Things drew a little
  diorama in perspective. Four small pieces round its corners (`things.txt` railing-tl, -tr, -bl,
  -br), asked for the railing alone, kept the layout. Its bars are a game pixel thin and lean, and
  the painted ones land a pixel off, so cut to the pixel railing's outline only the rails
  survived: `THINGGROW=2` (in `maptiles.swift thingpack`, passed through `paintthings.sh`) grows the
  outline by two game pixels, and white in the painting stays see-through. The farm's other
  fence, the cabins' palisade, is painted with the cabins.
- **The bed and the small table** indoors (800:33-34 and 35-36, `things.txt` bed and table,
  `preview-bedroom.png`): painted whole, flat from above. The sandstone floor round them in those
  tiles is ground now (`800:33-36` in `mapkinds.txt`), so the painting covers only the furniture.
  The bed is a little smaller than the pixel bed.
- **The inns' long tables and their stove** (680:57-59, 720:4-7, `things.txt` longtable and stove,
  `preview-inn.png`): the tables are in the floor's own browns and the stove stands against the
  wall, so their seeds were solid blocks with no white round them, and Draw Things painted them
  slanting, low or out of place (`raw/longtable-slanted-99.png`, `raw/longtable-low-7.png`,
  `raw/longtable-slanted-1987.png`, `raw/stove-chimney-99.png`, `raw/stove-dome-7.png`). Now each
  has its outline drawn by hand (`art/seeds/map/things/<name>-mask.png`, dark where it is the
  thing; `maptiles.swift` THINGMASK), so its seed is the thing alone on white, like the objects.
  Draw Things still re-centres and shrinks a lone thing, so the cut finds the painted thing and
  stretches it onto the outline's bounds (THINGFIT) and cuts a little wider (THINGGROW 2);
  `paintthings.sh` sets both for a thing with an outline. The tables' tiles are planks under
  them (`680:57-59` in `mapkinds.txt`). The table had to be asked for as an exact upright
  rectangle, not tilted, as the rug was. The stove is painted as a squarer stone oven with a fire;
  a dark sliver shows at its left, and pale specks between the tables' stools.
- **The bedrooms' cabinets, the castle's throne and its urns** (800:61-62 with 37-38 below them,
  720:16-17, 720:20; `things.txt` wardrobe, throne, urn; `preview-cabinet.png`, `preview-throne.png`):
  painted whole they came out as a wardrobe standing upright, a chair on a rug and a horn on its
  side (`raw/wardrobe-standing-99.png`, `raw/throne-chair-99.png`, `raw/urn-horn-99.png`,
  `raw/urn-half-7.png`); with outlines drawn by hand, as the tables, they fit. The cabinet's foot
  is drawn in the floor tiles below it, which are only ever under a cabinet, so it is a 2 x 2
  thing. With an outline, the cut keeps the tile's other pixels that aren't ground as the game
  draws them (the floor's grid lines, the brown strip along the wall), instead of the painted
  ground a painted tile has under it. A light patch shows under each cabinet's foot, where the
  painting doesn't reach the bottom of the outline.
  Since repainted: the 1987 cabinet slants like the tapestries, and painted that way it came out a
  box in a perspective of its own. Now it stands square to the room as the tables and beds do, its
  lid seen from as high above as the floor and its doors a short band facing the room: a plain
  drawing of one with the lid the larger part, painted with seed 11 (seed 7 turned it, showing a
  side, `raw/wardrobe-steep-7.png`), its cast shadow whitened, fitted onto an outline that is an
  upright rectangle over the old slanted shape (`things.txt` wardrobe, `raw/wardrobe-steep-11.png`,
  `raw/wardrobe-fit-11.png`).
- **The other buildings** are textures (way A, in the table above): set 360's stone halls take the
  slabs and its timber halls the boards; the desert towns (480) their paving and clay roofs; the
  dark ruins (440) and fortress (640) the darkened slabs as bricks, with the ruins' rubble as the
  road's cobbles.
- **Tried and dropped, round 6:** the cave walls'
  rock as a texture (`raw/caverock-plain-1987.png`, `preview-caverock-tried.png`) made the walls'
  stripes noisy and the cave mouths' gravel flat slabs, as the grey rock did the pebbles; the
  dungeons' carved walls (680) with the slabs' texture (`preview-dungeon-tried.png`) lost their
  nested squares (since given a pattern of their own, `dungeonwall` above). Tried again with a
  rock of their own (`raw/caveridge-plain-1987.png`, `preview-caveridge-tried.png`), the cave
  walls failed twice over: Draw Things painted a starburst, not an even rock, and the walls' black
  cracks, the same black as the void above them, stayed as pixels in broken lines like a barcode. The forest's banks of
  roots stay as pixels. Painted as a thing (a stretch of forest edge, 22 x 12 tiles, round
  1594, 248 in region 3), Draw Things twice ignored the clumps' layout: first whole standing trees
  (`raw/tried/forestedge-trees-1987.png`), then spiky starbursts (`raw/tried/forestedge-bursts-99.png`).
  Cut back into the root tiles, either turned the banks into faint brown smudges with stray strokes
  (`preview-forestedge-tried.png`). The rest stay as pixels. The forest edge and the timber hall's front (eaves, logs, door and side) were then painted with ChatGPT: their prompts are in `CHARACTER-PROMPTS.md`, under "Map scenery Draw Things couldn't paint".
- **The forest's banks of roots** (set 400, `things.txt` forestedge, `raw/forestedge-gpt.png`):
  ChatGPT kept every clump in the seed's place, size and lean, as gnarled roots round pale
  stones, a warmer brown than the pixels' dark grey. Cut to the pixel outline, the roots came out
  in blocky pieces, since they don't land exactly on the pixels; grown by two game pixels
  (`THINGGROW=2`) they keep their shapes, but that took in six tiles holding only the grass's
  specks (320:39, 41 and 400:35, 42, 44, 46), which are left out. The painting's edges blend into
  its white, which left a pale rim; `THINGTRIM=3` (new in `maptiles.swift thingpack`) trims that
  rim off. Fourteen tiles, checked in the game at two forest edges near Tambry
  (`preview-forestedge.png`, `preview-forestedge-game.png`, `preview-forestedge-game-2.png`). Left:
  a root here and there ends square at a tile's edge, where a tile cut from one place is used
  where the painting differs.
- **The cave walls** (set 760, `things.txt` cavewall, `raw/cavewall-gpt.png`): ChatGPT painted
  them as chunky lit faces of blue-grey rock with black cracks between them, every wall in the
  seed's place, the black and the floor left flat. It added a thin lip of rock along the
  passage's lower edges, where the pixels have jagged specks; it reads as rock in the game. Cut
  without the black void (680:0) and the boulders (760:34, 35, painted on their own): 24 tiles,
  checked in the game in a straight passage and a twisting tunnel (`preview-cavewall-game.png`,
  `preview-cavewall-game-2.png`). A few wall tiles of the twisting tunnels (760:7, 14, 16, 25,
  27-29) aren't in this stretch and stay as pixels; they don't stand out.
- **The frozen fall** in the snowy mountains (520:55-56, `things.txt` waterfall,
  `raw/waterfall-gpt.png`, `preview-waterfall-game.png`; the game calls it a cave in the
  hillside): ChatGPT painted the cleft as a fall of glossy blue ice with icicles in a square of
  grey rock. Cut whole, that square's rock was lighter than the painted mountain faces round it
  and showed as a block, so its rock and snow are now the mountains' textures (`520:55-56` in
  `mapkinds.txt`, as `560:0-54`) and only the ice is cut. Its edge steps with the pixels';
  growing the outline (`THINGGROW` 1 or 2) smoothed it but brought the square back.
- **The houses' sunlit sides** (280:4, 17, 18, `things.txt` houseside, `preview-houseside-game.png`):
  ChatGPT painted a whole house in place, in warm sandy stone; `utility/sprites/recolour.swift`
  turned it to the pixel side's cool grey (bbbbcc), keeping its shading
  (`raw/houseside-gpt-warm.png` as painted, `raw/houseside-gpt.png` recoloured). Only the side
  wall's three tiles are cut, as the roofs and fronts are textures: a smooth grey wall with soft
  streaks where the pixels had hard ones. Checked in the game in Marheim.
- **The timber halls' side strip** (360:46) came with their front, above.
- **The grey mountains** of the desert and volcanic lands (600, `preview-greymountains.png`): their
  sunlit faces (444455) are grey rock (`greyrock`, from `raw/greyrock-plain-1987.png`, calmed to
  4a4a5c), their navy shadows and light streaks kept, as on the brown mountains. The pebbles round
  their feet share that colour in the same tiles. Painting only the tiles with few pebbles left
  seams where a face crossed into a tile with pebbles, so it's every mountain tile (0-54), and the
  few pebbles in those tiles are smoothed into rock; the pebble fields' own tiles (55-63) keep
  their stones.
- **The things on the walls indoors, and the fires** (torch, banner, tapestry, shelves, doors,
  fire; seed 99, `preview-wallthings.png`): each with an outline drawn by hand, as the cabinets.
  Painted alone on white they cover only part of their outline, and where the wall's pixel art
  showed through the rest the torch and banner sat on a smear of their old pixels. Inside an
  outline, what isn't the thing is now filled from the nearest wall outside it (maptiles.swift
  thingpack, `behind`), so they sit on plain wall; the things before were cut again with it.
- **A cabin's window and the golden door** (`preview-windowdoor.png`), the last things indoors
  still in pixels, with outlines drawn by hand. The door runs into the tile beside it, so it is
  two tiles wide. Asked for a door, Draw Things painted an open door in its frame, smaller and
  upright (`raw/golddoor-99.png`, dropped); asked for the panel alone, with no frame or doorway,
  it painted the slanted slab the pixel art shows (seed 7).
- **Next:** nothing planned: every thing indoors is painted. Anything new against a wall or in
  its floor's colours can be painted the same way, with an outline drawn by hand.

### By kind

| Kind | Sets | Way | Done |
| --- | --- | --- | --- |
| **Ground cover:** grass, long grass, swamp, snow, sand, desert, crop fields, stony wastes | 320, 520, 240, 560, 600 | A | all |
| **Paths and roads:** dirt paths, the cobbled road, the towns' streets | 320, 240, 280, 360, 440 | A, with the edges from the tiles | all: dirt paths, the cobbled road, the streets' setts (280, 360) and the ruins' rubble (440, as the road's cobbles); set 440's few cobbles aren't worth it |
| **Shadows** of buildings and walls on the grass | 280, 360, 480 | A, darker grass | all |
| **Water:** rivers, lakes, banks, the sea, the waterfall, pools | 320, 520, 720, 840 | A; the waterfall B | all: rivers, lakes and their banks, the pools indoors; the frozen fall in the snowy mountains (520:55-56) painted by ChatGPT |
| **Lava** | 640 | A | all, with the stony ground round it |
| **Trees and forest:** canopy, trunks, the pine, shrubs, hedges | 400, 560, 320, 240 | A for the canopy, B for the forest's edges, C for lone trees and shrubs | all: the canopy (400); the banks of roots at the forest's edges (400, ChatGPT); a shrub (320), a fir in the snow (560), the desert's cacti and patches of cacti (520) |
| **Stones and rocks:** standing stones, boulders, boulder fields | 320, 400, 520, 600, 760 | C; boulder fields A | all: the stony wastes and boulder fields (520, 600); the standing stone, a boulder, a rock in the snow and the caves' boulders |
| **Mountains and cliffs:** brown, grey and snowy | 200, 600, 560 | A | all three: the sunlit faces painted rock or snow; on the brown and grey mountains the shadows and light streaks are the game's own pixels with the rock's grain (`a^b`) |
| **Building exteriors:** stone walls, towers, roofs, doors, bridges, sandstone and crystal buildings, ruins | 360, 280, 480, 440, 640 | B; A for roofs and repeated walls | all: the stone keep and its towers, the crystal palace, Azal's walls, the timber halls' fronts and the houses' sunlit sides (both ChatGPT) as things; the slab, shingle and clay roofs, the houses' slate fronts and doors, the stone halls, the ruins and the fortress as textures |
| **Farm things:** fences, gates, the well, the jetty, the graveyard's headstones | 240 | B; C for the headstones | all: the headstones, the cabins and their palisades, the graveyard's railing; set 240 has no well, gate or jetty of its own |
| **Interiors, walls and floors:** stone, wood panelling, sandstone, marble, tiled floors | 680, 720, 800, 840 | A | all: the plank, marble, sandstone and blue brick floors and the tavern's bar; the dungeons' carved walls (`dungeonwall`); the dark brick wall faces as the houses' fronts; the grey stonework and the wooden walls the game's own pixels with a rock or wood grain (`a^b`). The dungeons' slanted corners and edge tiles half black stay as pixels |
| **Interiors, furnishings:** tables, beds, chairs, chests, rugs, the throne, shelves, the fireplace | 680, 720, 800 | B, with outlines drawn by hand | all: the beds, tables, long tables, stove, cabinets, throne, urns, rugs, torches, banners, tapestries, shelves, doors, fires, a window and the golden door |
| **Caves and dungeons:** cave walls and floors, crystals, the starry void | 760, 840 | A for floors, B for cave walls | all: the cave floors; the cave walls (ChatGPT); the void's starry sky and red squares. A few twisting tunnels' wall tiles (760:7, 14, 16, 25, 27-29) and the blue crystals (760:43) stay as pixels |
