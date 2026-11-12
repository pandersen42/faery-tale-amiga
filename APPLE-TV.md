# The Faery Tale Adventure on Apple TV — a plan

What it would take to run this port privately on Paul's own Apple TV, played with a game pad
instead of keyboard and mouse. Nothing here has been built or tried on tvOS yet. Where a
statement comes from reading the code it says so and gives `file:line`; where it is an
assumption about tvOS, SDL or Apple's rules it says that, and those need checking before
relying on them. Line numbers are as of 11 November 2026 and will drift.

## What the code does now

- **Build.** `make` compiles every `*.c` with `gcc` (clang on the Mac), flags from
  `sdl2-config`, and links `-lSDL2_image` (`Makefile`). It is a debug build: `-O0` everywhere
  except `xbr.o` and `paintmap.o`, which run every frame and get `-O2`.
- **Shape of the program.** `main()` (`fmain.c:1302`) is the original game's own loop. It never
  returns to SDL: it blocks in `getkey()` (`fsubs.c:325`), `Delay()` (`amigaos.c:32`) and its
  own loops, and calls `sdl_endframe()` to present a frame. Game speed is tied to presenting
  frames with vsync (`SDL_RENDERER_PRESENTVSYNC`, `sdlsubs.c:221`); `Delay` adds 20 ms steps.
- **Files.** Every path is relative to the current directory: `assets/…` (PNG, BIN, fonts),
  `game/image`, `game/v6`, `game/songs`, `logs/FTA-gamerun.log` (`sdlsubs.c:175`, and the game
  refuses to start if it can't open it), screenshots in `logs/`, and saved games in the current
  directory (below).
- **Logging.** `FTA_LOG` is on (`amigaos.h:13`); `RUNLOGF` writes and flushes the log file and
  stdout on every call, including every key and many per-frame events.

## 1. Building for tvOS

**SDL2.** SDL2 supports tvOS: its Xcode project has tvOS targets and it builds an
xcframework; on tvOS `SDL.h` turns `main` into `SDL_main`, so `fmain.c`'s `main` should need no
change (it gets `SDL.h` through `ftale.h` → `amigaos.h`). SDL2 copes with a game that runs its
own blocking loop on iOS/tvOS, as long as it keeps pumping events, which this one does. SDL_image
also has a tvOS target. *Assumption, to confirm with a first spike.*

**One real catch in SDL_image.** The game depends on PNGs loading as 8-bit paletted surfaces
(`load_indexed_png`, `sdlsubs.c:875`, strips the transparency chunk so they stay `INDEX8`).
On Apple platforms SDL_image can use ImageIO, which may hand back 32-bit RGBA instead. Build
SDL_image for tvOS with its own PNG decoder (libpng or stb), not ImageIO, and check that a shape
sheet comes back `INDEX8`. This is the first thing the spike should prove.

**Project.** Either a hand-made Xcode project with a tvOS app target, or CMake with
`-G Xcode -DCMAKE_SYSTEM_NAME=tvOS`. The Xcode project is simpler to keep: one target, the same
`.c` files, `SDL2.xcframework` and `SDL2_image.xcframework` embedded, an `Info.plist`, an app
icon and top-shelf image (tvOS insists on layered icons; a flat one may do for a private build,
but check). Keep the Mac `Makefile` as it is. Build Release with `-O2` throughout; the `-O0`
debug build is unlikely to be fast enough on the Apple TV with the smoothing filter on.

**Assets.** `assets/` is 60 MB, of which `assets/hires/` is 59 MB (40 MB of that is the painted
ground in `assets/hires/map/`); `game/` is 1.1 MB. Copy both folders into the app bundle as
folder references so the relative layout survives. That is well under any tvOS size limit I
know of: the app bundle may be up to 4 GB, and older guidance capped the first install at 200 MB
with the rest as on-demand resources. *Check the current figures*, but at about 62 MB, and
with no App Store involved, on-demand resources are not needed. The painted art is still
growing, so keep an eye on the total.

**Paths.** At start, `chdir()` to `SDL_GetBasePath()` (the bundle's resources) so every
existing `assets/` and `game/` path keeps working unchanged. Writes must go elsewhere (next
section). The bundle is read-only.

**Things that assume a desktop**, all in `sdlsubs.c`:

- the window is `640 × 400 × sdl_window_scale` (`:205`, scale `:39`); on tvOS it should be a
  full-screen window sized by the system;
- `sdl_update_cursor` builds a new colour cursor twice a frame (`:250`, `:259`); remove it on
  tvOS (it also leaks on the Mac);
- the window icon (`:213`), the debug window (`DEBUG_WINDOW`), and the Ctrl+C/Ctrl+Esc quit;
- command-line switches (`-ending`, `-pixelmap`, `-f`, `fmain.c:1314`) only exist as Xcode
  scheme launch arguments on tvOS, which is fine for development;
- quitting calls `exit()` (`sdl_exit`). A tvOS app that exits looks like a crash; harmless
  privately, but nicer to return to the title.

**App lifecycle.** When Paul presses Home the app goes to the background and may be killed
later without warning. SDL delivers `SDL_APP_WILLENTERBACKGROUND` and friends; these need an
event filter (they must be handled at once, not queued), the game must stop rendering while in
the background, and it should write a "suspend" save so progress is not lost. The game has no
autosave of its own.

## 2. Saved games and settings

**What writes files now (checked):**

| What | Where | Code |
| --- | --- | --- |
| Saved games, slots A–H | `.faery_tale_A.save` … in the current directory | `fmain2.c:2017` |
| Run log | `logs/FTA-gamerun.log` | `sdlsubs.c:175` |
| Screenshots (\` key, and on quit) | `logs/` | `sdlsubs.c:455` |
| Raw asset dumps | `raw_assets/` | only when the `SAVE_*` switches in `ftale.h` are on (they are off) |

Settings are not saved at all: Music and Sound are menu toggles held in `menus[GAME]`, and the
painted-art and smoothing switches are in memory only.

**A save is small:** about 1.5 KB (the hero's variables, up to 20 actors, three inventories,
missiles, extents and object lists, `fmain2.c:2028–2044`, `fmain.c:5409`). Eight slots are
about 12 KB.

**A save is a raw memory dump, and one part is fragile.** `saveload(&map_x, 80)`
(`fmain2.c:2028`) writes the 80 bytes that follow `map_x`, trusting the compiler to lay out the
globals declared after it (`fmain.c:617` onwards) one after another in source order. C doesn't
promise that, and there is a `static int show_ending` in the middle of the run. A tvOS build
(different optimisation, linker) could lay them out differently, so a save would restore the
wrong variables, and Mac saves would not load on the TV. Before porting, gather those variables
into one struct and save that, with a version number at the front.

**Where saves should go on tvOS.** tvOS gives an app no lasting Documents folder; the Caches
folder can be purged by the system at any time. The options:

- **`NSUserDefaults`** (local key-value store). Persistent, but small: Apple's documented limit on
  tvOS is around 500 KB–1 MB (*check*). Eight 1.5 KB slots plus settings fit easily. Works with
  any signing, including a free Apple ID. Lost if the app is deleted.
- **iCloud key-value store** (`NSUbiquitousKeyValueStore`). 1 MB in total, synced, survives
  deleting the app. Needs the iCloud capability, which needs the paid Developer Program.
- **CloudKit.** More than this needs.
- **Caches.** Fine for the log and screenshots; never for saves.

Recommendation: a small save layer with two functions (`store_put(name, bytes, len)`,
`store_get(…)`) used by `savegame()` in place of `fopen`. On tvOS it writes `NSUserDefaults`
now, and also mirrors to the iCloud key-value store once Paul is enrolled; on the Mac it keeps
writing files. Keep the 8 slots as 8 keys, plus one for the suspend save and one for settings.
As a backup, Xcode can download a development-installed app's data container to the Mac
(*believed to work for tvOS too; check*).

The log should go to Caches or to stdout only (Xcode shows stdout), and `sdl_init` must not give
up when it can't open it. Turn `FTA_LOG` off or down for normal play: flushing a file on every
`RUNLOGF` costs time.

## 3. Display

**Original resolution.** The game draws a low-resolution 320-wide play area (288 × 140 shown,
`fmain.c:1518–1520`) above a high-resolution 640 × 57 text and menu panel (`ftale.h:34–36`).

**How the port scales it.** Everything is drawn into a 640 × 400 space (lo-res pixels doubled
both ways, hi-res pixels doubled down only, `sdlsubs.c:385–391`), then the renderer scales by
`sdl_window_scale` = 2 to a 1280 × 800 window. With smoothing on (F12, default on,
`sdlsubs.c:288`) the play area is turned to RGB and run through the 2xBR filter twice to 4×
(1152 × 560), with the painted ground composed in (`smooth_frame`, `paintmap_compose`).
Painted sprites, pages and lettering are then drawn over it by `hires_draw`
(`sdlsubs.c:442`). Pixels are square: the Amiga's taller pixels (`Y_ASPECT`, `sdlsubs.c:40`)
are not reproduced.

**On a TV.** 640 × 400 is 16:10. At 1080p the whole picture scales by 2.7 to 1728 × 1080,
with narrow bars at the sides. At 4K, with high-DPI enabled, the drawable is 3840 × 2160 and
the same picture is 3456 × 2160; the 4× smoothed play area and the 4× painted art are then
stretched a further 1.35×, so 4K looks no sharper than 1080p unless the art is painted larger.
Use `SDL_RenderSetLogicalSize(640, 400)` (or work out the rectangle by hand) instead of the
fixed scale, and replace `sdl_window_scale` in `ft_mouse_pos` and the drawing code.

**Overscan and the safe area.** Apple's guidance for TV is to keep important content about
60 px from the top and bottom and 80–90 px from the sides of a 1920 × 1080 screen, because some
TVs crop the edge. The menu panel and status line sit at the very bottom of this game's picture.
At a scale of 2.4 (1536 × 960) everything is inside that margin. Offer a "Picture size"
setting, *Full* (2.7) or *Inside the safe area* (2.4), and default to the safe one. Most modern
TVs show the whole picture, so *Full* will usually be fine. An optional 4:3 stretch (640 × 480,
as the Amiga looked) could sit in the same setting.

**Frame rate.** Because game speed follows vsync, the Apple TV's output rate matters. At 60 Hz
it matches the Mac. If the Apple TV is set to 50 Hz, or "Match Frame Rate" switches it, the game
would run at five-sixths speed. *Check what the TV ends up at*; if it is a problem, pace the
loop by time rather than by `SDL_RenderPresent`.

## 4. Game-pad controls

**What the keyboard and mouse actually do (checked).** Input reaches the game as Amiga key codes
in a ring buffer: `sdl_pump` (`sdlsubs.c:680`) translates SDL keys through `sdl_to_ft_key`
(`:587`) into `add_to_keybuf`; the main loop reads them with `getkey()` (`fmain.c:1577`).

- **Walking**: keypad 1–9 give codes 20–29, held (`fmain.c:1593`); eight directions, keypad 5
  stops. Or hold the left button on the compass, a 3 × 3 grid in the panel
  (`decode_mouse`, `fsubs.c:2125`).
- **Fighting**: keypad 0 held, or the right mouse button held (`fmain.c:1822`). The hero fights
  or shoots in the direction he faces.
- **Commands**: a left click in the menu panel becomes the key `'a' + slot` (`ft_mouse_button`,
  `sdlsubs.c:506`); letter shortcuts come from `letter_list` (`fmain.c:602`), listed in
  `KEYS.md`.
- **The mouse never aims anything.** It is clamped to the panel (`FTMOUSE_MIN_Y` 147,
  `ftale.h:332`); it only clicks menu words and the compass. Nothing in the play area is
  pointed at, so the pad needs no cursor for play.

**What exists for pads now.** SDL opens a game controller when one connects, and since
12 November 2026 its events reach the game: `pad.c` turns them into the keyboard's codes
through `add_to_keybuf`, as proposed below. Built: the left stick walks (eight 45° sectors, a
dead zone, settled once per `sdl_pump` because a move's two axes come as two events); A and R2
fight, held, as long as either is; B Look, X Take, Y Say, L3 Ask, R3 Yell; L1/R1 step through
the weapons the hero carries; Menu is Space (pause, skip the opening); View is the inventory.
Each button's key goes down and up with the button, and a pad taken away lets go of what it
held. Not built: the d-pad's panel highlight, the L2 magic wheel and the Menu pause list
(section 5), which need drawing; until then the d-pad, L2 and the right stick do nothing.
`tests/input.c` pushes pad events through `sdl_pump` and checks the codes (`make test`). The
joystick branch of `decode_mouse` is still a TODO (`fsubs.c:2157`); nothing needs it.

**The seam.** Translate pad input into the same key codes the keyboard produces, through
`add_to_keybuf`, and the game needs no changes: walk = codes 20–29 down/up, fight = `'0'`
down/up, commands = their letters, panel slots = `'a' + slot` down then up.

**Proposed mapping** (positions named as on an Xbox-style pad; on a PlayStation pad A is Cross,
B Circle, X Square, Y Triangle):

| Control | In play |
| --- | --- |
| Left stick | Walk, eight directions (45° sectors, dead zone); let go to stop |
| D-pad | Move the highlight over the menu panel (see section 5) |
| A | Fight, held (the original joystick's fire button). Select, while the panel highlight is showing |
| B | Look. Hide the panel highlight, while it is showing |
| X | Take |
| Y | Say |
| L1 / R1 | Previous / next weapon the hero owns (Dirk, Mace, Sword, Bow, Wand; keys 1–5) |
| L2, held | Magic wheel: the right stick picks one of the owned magic items, releasing L2 uses it |
| R2, held | Fight (same as A, for those who prefer a trigger) |
| L3 (press left stick) | Ask |
| R3 (press right stick) | Yell |
| Menu (≡) | Pause, and open the pause list (Resume, Save, Load, Settings, Quit) |
| Options / View (⧉) | Inventory (Items → List); any button closes it |

Elsewhere: during the opening, A or Menu skips it (the game waits for Space, `fmain.c:1425`);
on placards, the inventory and the map, any button continues (any key-down does,
`fmain.c:1584`). Every command, including Buy, Give, Use → Key and the less common Lasso and
Shell, stays reachable through the panel highlight, so nothing depends on remembering the
shortcuts.

**Siri Remote.** It has a touch surface, one click and Menu/Back; it can't sensibly walk and
fight at once. Recommendation: make the game for an extended game pad, show "Connect a game
controller" when there is none, and let the remote do only what it does well: move through the
pause list and settings, and get back to the Home screen. In SDL the remote appears as a
controller (`SDL_HINT_TV_REMOTE_AS_JOYSTICK`), and whether the Menu button goes to the game or to
tvOS is set by `SDL_HINT_APPLE_TV_CONTROLLER_UI_EVENTS`. *Check both on the device.* As for
declaring a controller required: the Info.plist keys I know are `GCSupportedGameControllers`
(listing `ExtendedGamepad`) and `GCSupportsControllerUserInteraction`; "requires a game
controller" was an App Store Connect setting. *Check the current names.* For a private build
none of this is enforced, so it doesn't matter much.

## 5. The on-screen command menu

**What the menus really are (checked, `fmain.c:581–598`, `print_options` `:4342`).** The panel
holds 12 slots in six rows of two columns. In the five main menus the first five slots are the
categories (Items, Magic, Talk, Buy, Game) and the rest are that category's entries:

| Menu | Entries |
| --- | --- |
| Items | List, Take, Look, Use →, Give → |
| Magic | Stone, Jewel, Vial, Orb, Totem, Ring, Skull (only those the hero owns are shown) |
| Talk | Yell, Say, Ask |
| Buy | Food, Arrow, Vial, Mace, Sword, Bow, Totem |
| Game | Pause, Music, Sound (toggles), Quit →, Load → |

Sub-menus: **Use** fills the whole panel with Dirk, Mace, Sword, Bow, Wand, Lasso, Shell, Key →,
Sun (owned only; up to 9); **Key** shows the categories plus Gold, Green, Blue, Red, Grey, White
(owned only); **Give** shows Gold, Writ, Bone; **Quit** gives Save → or Exit (Exit ends the
game, `fmain.c:5015`; `KEYS.md` says it leaves the menu, which looks wrong); **Save/Load** shows
slots A–H. So there are three levels at most (Items → Use → Key → colour) and never more than
12 entries on screen, but the entries change with what the hero owns.

**The alternatives.**

*A cursor moved over the original panel.* Either a free pointer pushed by the stick, or a
highlight that jumps from slot to slot with the d-pad. The free pointer is slow and fiddly. The
jumping highlight is good: it is the original panel, so it covers every menu and sub-menu with
no new screens, follows `print_options` automatically as entries appear and disappear, and the
code is small (track the slot, draw a frame round it, send `'a' + slot`). The panel is readable
on a TV: at 1080p the menu words are about 40 px tall. Against it: several presses for a deep
command, and the game carries on while you navigate, exactly as it did with the mouse.

*A radial (pie) menu on a held button.* Quick and can be used without looking once learnt, but
works for one level of up to eight entries. Here: Use has nine, the categories nest, Buy and
Magic each have seven plus the five categories. It suits one list only. Magic fits it exactly:
seven items, one level, needed in a hurry in a fight.

*A pop-up list menu.* A vertical list the port draws over the play area. Easy to read and to
drive, but it duplicates the panel that is already on screen, needs its own drawing in two art
styles, and has to be kept in step with the game's menu state. Worth it only for things the
panel doesn't have: the port's own settings, and a pause list.

*Shoulders cycle categories, face buttons pick.* Fits five categories, but face buttons give
four choices and Buy and Magic have seven; it would need pages within pages, and it takes the
shoulders and face buttons away from play.

*Direct shortcuts on the pad.* Fastest for what is used most: Take, Say, Look, Ask, Yell,
weapon change, inventory. Can't cover everything; a pad has about a dozen buttons and the game
has over forty commands.

**Recommendation: a combination.**

1. **The jumping highlight over the original panel** (d-pad, A selects, B hides it) as the
   complete way to reach every command. It keeps the original look and needs the least new
   code. While it shows, the left stick still walks and R2 still fights.
2. **Direct shortcuts** for the everyday commands, as in the table in section 4.
3. **A magic wheel on L2**, the one place where a radial fits the game's own menu.
4. **A small pop-up pause list on Menu** for Resume, Save, Load, Settings and Quit. Save and
   Load open the game's own A–H slot menu in the panel (with the highlight on it), since
   choosing a slot needs the mouse today: there is no key for it.

## 6. Original or painted imagery

**What exists (checked).** There are already two switches, both live:

- `hires_enabled` (`hires.c:12`, on by default), flipped by **F10** (`sdlsubs.c:719`). It gates
  `hires_frame` (`hires.c:365`), so sprites are drawn as the originals into the page bitmaps
  instead of being recorded as painted ones, and `hires_draw` (`hires.c:1419`), which draws the
  painted sprites, painted pages (the opening's book, placards, compass) and the painted lettering
  over everything. The game always draws its original pictures and text into the bitmaps as
  well, and painted images are loaded whether or not the switch is on (`hires_attach`
  `hires.c:343`, `hires_page_load` `:611`), so turning it either way should take effect on the
  next frame.
- `paintmap_enabled` (`paintmap.c:26`), the painted ground, checked every frame
  (`paintmap.c:400`), but today only set by `-pixelmap`/`-paintedmap` at start-up
  (`fmain.c:1318`). It only has an effect while smoothing is on, because it composes into the
  smoothed picture.
- `sdl_smooth` (F12) for the 2xBR filter.

So "switch live" is largely there already. What needs doing:

- One setting, **Artwork: Painted / Original**, that sets all three together. Painted = painted
  sprites, pages, lettering and ground, smoothing on. Original = all off, the Amiga pixels
  scaled sharply. Smoothing could stay a separate "Smooth the original pixels" choice under
  Original, if Paul wants it.
- At start-up, read the setting before the first picture loads. If Original is chosen, skip
  loading painted images to save memory and start-up time, and load them only when the setting
  is changed to Painted (`hires_attach` would need to load them later for sheets already in
  use).
- Test switching during the opening, a placard, the inventory and normal play; I have not run
  it, so a stale frame or a missing sprite for one frame is possible.

**Partly painted things.** A sheet with only some frames painted already mixes: frames listed
in the `sets` table in `hires.c` are painted, others fall back to the original sprite. The Ogre,
for instance, lists only even frames. That will look odd on a large TV mid-animation. Two ways:
leave it (work in progress shows), or add a per-sheet "complete" flag so a sheet's painted
frames are used only when all of them exist. Ground kinds without a texture are left as they
were (`have_tex`, `paintmap.c:45`), which looks less jarring.

**Where the setting lives and how it is shown.** In `NSUserDefaults` alongside the others
(section 2), read at start. The Settings screen opens from the pause list; it is a short list
the port draws itself: Artwork, Picture size, Music, Sound (these two persisted, replacing the
game's in-memory toggles), and perhaps Smoothing. Up/down moves, left/right or A changes a
value, and the change applies at once, so Paul sees the art switch behind the menu. B or Menu
closes it; there is no Done or Save button, matching his Mac settings windows. This game has
no difficulty level, so the "start on the easiest level" convention doesn't apply. Painted
should be the default.

## 7. Text entry and other keyboard assumptions

**Text entry: none in normal play.** The only typed input is the copy-protection questions
(`copy_protect_junk`, `fmain2.c:1842`), which are switched off with `#if 0` (`fmain.c:1491`).
Keep them off; if they were ever wanted, they would need the tvOS on-screen keyboard. Nothing
else asks for typing: talking is Say/Ask/Yell, and save slots are letters chosen from a menu.

**Other keyboard assumptions:**

- the debug cheats on Ctrl and fast time on Alt (`fmain.c:1609–1718`, `sdlsubs.c:712`): leave
  them out of the pad mapping;
- Space to pause and to skip the opening: mapped to Menu and A;
- the screenshot key and its `logs/` folder: drop, or write to Caches;
- the F10/F12 developer switches: replaced by the Settings screen.

## 8. Order of work and main risks

**Order of work.** Most of it can be done and tested on the Mac first, with a pad connected to
the Mac, before any Apple TV is involved.

1. **On the Mac.** Add pad input feeding `add_to_keybuf`; the panel
   highlight; shortcuts; the magic wheel; the pause list and Settings screen; a settings store;
   the save layer with the `map_x` block turned into a versioned struct; logs out of the way.
   All of this improves the Mac game too.
2. **tvOS spike.** Xcode project, SDL2 and SDL_image for tvOS (no ImageIO), assets in the bundle,
   `chdir` to the base path, run in the tvOS Simulator. Prove: paletted PNGs load, it runs at
   full speed in Release, memory is reasonable.
3. **Display.** Logical-size scaling, the safe-area setting, high-DPI for 4K.
4. **On the Apple TV.** Pair it with Xcode over the network (on the Apple TV: Settings → Remotes
   and Devices → Remote App and Devices; then Xcode's Devices window), sign with a free Apple
   ID, run, play.
5. **Lifecycle.** Background and foreground handling and the suspend save.
6. **After enrolment.** iCloud key-value mirroring of saves, and a longer-lived install.

**Installing privately: now and later.**

- **Now (free Apple ID).** Xcode installs to the Apple TV; the app stops launching after 7 days
  and is re-run from Xcode to renew it; saves in `NSUserDefaults` should survive the
  reinstall as long as the bundle ID and team stay the same (*check*). *Whether free
  provisioning works for tvOS at all needs checking*: I believe it does, but am not sure. If it
  doesn't, steps 1–3 and 5 can still be done on the Mac and in the Simulator now, with the Apple
  TV waiting for enrolment.
- **Later (paid Developer Program, after the move).** Either a development profile valid for a
  year (register the Apple TV, install from Xcode, renew yearly), or TestFlight internal testing:
  upload builds to App Store Connect, no review for internal testers, install from the
  TestFlight app on the Apple TV, each build lasts 90 days. TestFlight is the least effort day to
  day. It does mean uploading the game, copyrighted data included, to Apple, though it is never
  made public; that is Paul's call. The paid membership also brings the iCloud capability for
  synced saves.

**Main risks.**

- **SDL_image on tvOS returning RGBA instead of paletted surfaces**, which would break every
  sprite and tile. Settle it first.
- **Saved games depending on the order of globals** (`fmain2.c:2028`). Fix before relying on
  saves on either machine.
- **Performance.** Two 2xBR passes and the painted-ground composite run on the CPU every frame,
  plus the painted overlays; fine on the Mac, unmeasured on an Apple TV. Release build first;
  if too slow, move the filter to the GPU or drop to one pass.
- **Memory.** The painted ground alone allocates 48 MB (`paintmap.c:44`), and painted frames are
  decoded to 32-bit. Apple TV 4K models have 3–4 GB, the Apple TV HD 2 GB (*check*). Measure
  with Instruments.
- **Game speed tied to vsync**, and a TV at 50 Hz.
- **Background and termination.** The blocking main loop must not render while in the
  background, and progress is lost if tvOS kills the app with no save.
- **Free provisioning on tvOS** may not exist, and the 7-day renewal is a chore.
- **The art keeps moving.** Other work is changing `hires.c`'s table and `assets/hires/` daily;
  the tvOS project should take the folders as they are rather than list files, so it follows
  along without edits.
