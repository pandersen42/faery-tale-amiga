# Code quality, and a plan for tests

An assessment of the port's code as it stands, what to improve first, and how to put unit tests
and end-to-end tests round it. Nothing here has been changed in the code. Line numbers are as of
11 November 2026 and will drift; other work is changing `hires.c`, `paintmap.c` and the art
daily.

## The ground rule

The 1987 code (`fmain.c`, `fmain2.c`, `fsubs.c`, `narr.c`, `fsupp.c`, and the parts of
`gdriver.c` and `hdrive.c` that translate the original assembler) is the game. The aim is a
faithful port, so a change there must not change how the game plays. In that code the only
changes worth making are for safety: undefined behaviour, buffer overruns, uninitialised reads,
type-size and endianness assumptions. Each one goes in only after a characterisation test has
pinned down what the code does now.

The modern layers can be refactored freely: the Amiga shim (`amigaos.c/.h`), the SDL layer
(`sdlsubs.c`, the SDL side of `gdriver.c` and `hdrive.c`), and the new code (`hires.c`,
`paintmap.c`, `xbr.c`, `makebitmap.c`, `utility/`).

## What I checked, and how

Everything was built and run from a copy of the `.c` and `.h` files in a scratch directory
outside the repo, taken at about 14:45 on 11 November. The repo was only read.

- Sizes: `wc -l`, and an `awk` pass that measures each function from its `{` to `}` in column 1
  (the house style puts both there).
- Warnings: `clang -Wall -Wextra`, then `-Wall -Wextra -Wshadow -Wconversion -Wsign-conversion
  -Wcast-align -Wcast-qual -Wpointer-arith -Wstrict-prototypes -Wmissing-prototypes
  -Wimplicit-fallthrough -Wunreachable-code -Wformat=2 -Wundef -Wpadded`, each file on its own,
  duplicates from shared headers removed.
- Static analyser: `clang --analyze` on every file.
- Sanitisers: a build with `-fsanitize=address,undefined`, run headless
  (`SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy`) for about a minute, from a run directory with
  symlinks to `assets/` and `game/` and its own `logs/`.
- Determinism: two plain builds run side by side for 30 seconds, their logs compared.
- Variants: `-DNDEBUG`; `FTA_LOG` removed; `-funsigned-char`; `ORIGINAL_MAP_DATA` and
  `ORIGINAL_OBJECT_DATA` set to 1.
- Save layout: `nm -n` on the repo's own `fta` binary, to see where the saved globals really sit.
- Leaks (added later the same afternoon, from a copy taken at 15:27): a read of every
  allocation and free, then `leaks`, `heap` and `malloc_history` on headless and windowed runs
  of up to 160 seconds. Details under "Memory leaks".

Tools: Apple clang 21, sdl2-compat 2.32.74 over SDL3 3.4.18, SDL2_image 2.8.12 (Homebrew).
`clang-format`, `clang-tidy`, `scan-build` and `cppcheck` are not installed, so they were not
run.

## 1. Assessment

### Size and shape

About 17,900 lines in the root, of which a good share is the original 68000 assembler kept as
comments beside its C translation (`fsubs.c` has 2,021 comment lines out of 2,865; `narr.c` 609
of 1,106). That's heritage and worth keeping: it is the reference for what each routine must do.

| File | Lines | Kind |
| --- | --- | --- |
| `fmain.c` | 5,424 | original |
| `fsubs.c` | 2,865 | original (asm translated) |
| `fmain2.c` | 2,386 | original |
| `hires.c` | 1,491 | modern |
| `sdlsubs.c` | 1,213 | modern |
| `narr.c` | 1,106 | original (text) |
| `gdriver.c` | 956 | mixed |
| `paintmap.c` | 544 | modern |
| `ftale.h`, `amigaos.c/.h` | 519, 469, 278 | shared, shim |
| the rest | under 200 each | |

The biggest functions:

| Function | Lines | Where |
| --- | --- | --- |
| `main` (the whole game loop) | 2,412 | `fmain.c:1303` |
| `do_option` (every menu command) | 661 | `fmain.c:4420` |
| `open_all` | 257 | `fmain.c:779` |
| `sdl_pump` | 188 | `sdlsubs.c:681` |
| `revive` | 143 | `fmain.c:4012` |

`main` and `do_option` are the original's shape and should stay as they are: splitting them is
exactly the kind of change that alters play by accident. `sdl_pump` (188 lines) and
`paintmap_compose` (145) were modern and have been split (item 15): `sdl_pump` on 12 November
2026, `paintmap_compose` to 61 lines on 13 November.

### Globals and coupling

The linked game has about 308 external and 61 file-static data symbols, and the headers declare
79 `extern`s. The original shares nearly all its state through globals, including the
single-letter `i`, `j`, `k`, `n` (`fmain.c:506–507`), which `main`'s own locals then shadow
(`fmain.c:1304–1305`). That's the original's design; the practical consequence for tests is that
state can't be reset between tests, so each test that touches game code should run in its own
process.

The modern code is better contained (`hires.c`, `paintmap.c`, `xbr.c` keep their state
`static`) but reaches into the game through `ftale.h` globals (`current_loads`, `fp_drawing`)
and hard-coded relative paths (`assets/…`, `logs/…`), which is the main thing a test has to work
round.

### Compiler warnings

The Makefile's own `-Wall -Wextra -Werror` build is clean. At the stricter level there are 596
distinct warnings in the project's files (182 of them `-Wpadded`, which is informational):

| Warning | Count | Where mostly |
| --- | --- | --- |
| `-Wimplicit-int-conversion` | 200 | original: `int` into `char`/`UBYTE`/`int16_t` |
| `-Wsign-conversion` | 179 | everywhere |
| `-Wimplicit-int-float-conversion` | 69 | SDL layer, `hires.c` |
| `-Wshadow` | 67 | `amigaos.c`, `fmain.c`, `gdriver.c` |
| `-Wgnu-pointer-arith` | 12 | arithmetic on `void *` |
| `-Wstrict-prototypes` | 11 | `()` instead of `(void)` |
| `-Wcast-align` | 9 | byte buffers read as 16/32-bit |
| others | 21 | float conversion, missing prototypes, `#if` on undefined names |

By file: `fmain.c` 241, `fmain2.c` 79, `hires.c` 68, `sdlsubs.c` 64, `fsubs.c` 43, `amigaos.c`
35.

The conversion warnings in the original code are nearly all deliberate narrowing (a value known
to fit, stored in a `char` as the 1987 code did). They are not worth silencing one by one there.
The ones that matter:

- **Two locals shadow locals**, not globals: `char k` inside the actor loop shadows `main`'s
  `k` (`fmain.c:1913`), and another at `fmain.c:3228`. Harmless now, but a trap for anyone
  editing that loop.
- **`-Wcast-align`**, which is undefined behaviour in C and turned up at run time (below).

**The modern files, since 14 November 2026** (item 21): `hires`, `xbr`, `sdlsubs`, `amigaos`,
`testdrive`, `settings`, `paintmap` and `pad` build with `-Wshadow -Wcast-align` as well as
`-Wstrict-prototypes`, and are clean. All 24 shadows there hid three 1987 globals with short
names (`v`, `rp`, `wt`): parameters and loop counters, renamed (`port`, `row`, `x` and so on).
The 6 casts were rows of 32-bit SDL surfaces read as `uint32_t`, which SDL keeps aligned; they go
through `pixel_row` (`hires.h`), which says so in one place.

### Static analyser

`clang --analyze` reports 24 findings: 14 `unix.Stream` (reads after a possible EOF, all in
`OpenFont`, `amigaos.c:212–221`, and `read_score`, `fmain2.c:1187–1195`: the return values of
`fread` are ignored; both fixed since, see item 10), 7 dead stores, 1 possible null dereference in `draw_shadow`
(`hires.c:1399`; I think it's a false positive, as `live()` guards the other path), and 2 that
point at the save code (`fmain2.c:2102`, `2106`): `saveload(&map_x, 80)` passes a 2-byte object
and reads or writes 80 bytes from it. That's the save problem below.

**Now 8** (11 November 2026, `make analyze`): the 7 dead stores and the `draw_shadow` one, the
rest gone with the save and `fread` fixes. The `draw_shadow` finding is a false positive: `ink`
is only ever set together with `bm` (`hires.c:633–636`), so `live(i)` means `bm` isn't null;
the analyser takes the earlier `shadows[i].bm &&` test to mean it can be. All 8 are the
baseline in `tests/analyze-baseline.txt`. **Now 7** (14 November 2026, item 23): `draw_shadow` tests `bm` itself
as well, so the false positive is gone; the 7 left are dead stores in the 1987 code.

### Sanitiser run

From a cold start through the legals, the opening and into play in Tambry (about a minute), ASan
found nothing and UBSan found one thing:

```
fmain.c:1158:30: runtime error: load of misaligned address … for type 'uint32_t'
    #0 read_sample fmain.c:1158
```

`read_sample` reads each sample's length as `*(uint32_t *)smem` from a byte buffer. It works on
Apple silicon and Intel, but it's undefined behaviour and would trap on some CPUs. The other
`-Wcast-align` sites (`amigaos.c:118`, `gdriver.c:806` and a few more) are the same pattern.

**Fixed** (11 November 2026). `read_sample` now reads each length with `read_be32`
(`sdlsubs.c`), which builds the number from its four bytes, so it works at any address and on
any host, before or after `sdl_init` sets `big_endian`. `ChangeSprite` (`amigaos.c`) reads the
pointer's words with `memcpy` (they're native `uint16_t` from `sprite_data`, aligned in practice,
but the function took a byte pointer), and `music_mix` (`gdriver.c`) writes its samples with
`memcpy`. Checked with UBSan builds run headless for a minute: before, UBSan stopped the game at
`fmain.c:1158` on the fourth sample (exit 134); after, no reports, and the six sample lengths
(1012, 684, 786, 1604, 952, 550) match the old build's exactly. The `-Wcast-align` warnings left
are row pointers into SDL's own 32-bit surfaces (`hires.c:465`, `:1373`, `:1374`, `:1489`,
`:1490`; `paintmap.c:123`), which SDL aligns and which read no Amiga data, so they stay.

### Portability

- **`char` signedness: a real hazard.** The original relies on `char` being signed: actor
  fields such as `environ`, `goal`, `state` are `char` (`ftale.h`, `struct shape`) and are set
  to and compared with negative values (`anim_list[0].environ = -2`, `fmain.c:1905`). Apple's
  arm64 and x86 ABIs make `char` signed, so the Mac is fine. On Linux on ARM, and some other
  targets, `char` is unsigned. Built with `-funsigned-char`, clang warns that seven comparisons
  in `fmain.c` (`:2073`, `:2103`, `:2105`, `:2151`, `:2153`, `:2195`, `:2319`) become always
  false, so the game would behave differently. One flag, `-fsigned-char`, fixes it everywhere.
  **Done** (11 November 2026): `-fsigned-char` is in the Makefile's `CFLAGS`. Compiled as
  unsigned with the flag after it, the seven warnings are gone; on the Mac the machine code of
  all 13 objects is identical with and without it.
- **Integer sizes.** The worry about the Amiga's 16-bit `int` is smaller than it looks. The
  assembler reads its arguments as longs at 4-byte offsets (`move.l 4+8(sp),d0` in `_newx`,
  `asm_68k/fsubs.asm`), which suggests the C was built with 32-bit `int` (Aztec's `+L`).
  *That's an inference from the assembler, not a fact I could confirm.* The remaining 16-bit
  behaviour is in explicit `short`s and in word-sized assembler operations (`add.w`, `and.w`),
  which the C translations reproduce with masks such as `& 0x7fff` (`newx`, `fsubs.c:1703`).
  Those translations are exactly what characterisation tests should pin down.
- **Endianness.** Data read from the Amiga disk image and `game/songs` is big-endian and goes
  through `swap_endian`. `big_endian` is only set in `sdl_init` (`sdlsubs.c:184`), so anything
  that swaps before that, or in a test that doesn't call it, assumes little-endian. Save files
  are written in the machine's own byte order, so they wouldn't move between a little-endian and
  a big-endian machine (unlikely to matter now).
- **Struct layout.** `struct shape` (22 bytes), `struct object` (6), `struct extent` (12) and
  `struct missile` go to disk as raw bytes. They have no padding on today's compilers, and the
  port already took the one pointer out of `struct shape`. Nothing checks that, though; a
  `_Static_assert` on each size would.
- **Pointer casts.** `BYTE * pia = (BYTE *)"\xff"` (`fmain.c:1571`) points a non-const pointer
  at a string literal standing in for the joystick port. Fine while nothing writes through it.

### Saved games: worse than APPLE-TV.md says

APPLE-TV.md notes that `saveload(&map_x, 80)` (`fmain2.c:2028`) trusts the globals after
`map_x` to be laid out in source order. **They already aren't.** In the repo's `fta`, the
linker has placed these uninitialised globals in alphabetical order (`nm -n fta`). The 80 bytes
from `map_x` are, in fact, `map_y`, `mdex`, `missile_list`, `mixflag`, `n`, `nearest`,
`nearest_person` and `new_region`, ending exactly where the pointer `nextshape` begins.

So a save does **not** record `hero_x`/`hero_y`, `brave`, `luck`, `kind`, `wealth`, `hunger`,
`fatigue`, `brother`, `princess`, `daynight`, `lightlevel` or the timers that the block was
meant to carry. The hero's position still comes back through `anim_list`, which may be why this
has gone unnoticed. Likewise `saveload(&anix, 6)` saves `anix`, `anix2` and then `aoff`, where
the original meant `mdex`.

Even in source order the block would be wrong now: the port inserted `cheat1`, `cheat2` and
`static int show_ending` into the middle of it (`fmain.c:622–624`), and the original's own
comments (`/* 18 */ … /* 28 */`) add up to 80 bytes without them. Any new global whose name sorts
between `map_x` and `nextshape` would change the save format again.

*This comes from the symbol addresses and reading the code. I didn't load a game to watch the
stats fail to come back;* the save round-trip test in section 4 would show it.

Loading also trusts the counts in the file: `anix` sizes the read into `anim_list[20]`
(`fmain2.c:2035`) and `mapobs[i]` sizes the reads into `ob_table[i]` (`:2047`). A damaged or
older save overruns those arrays.

**Fixed** (11 November 2026), and confirmed first. A scratch build with a hook that sets
distinct stats, saves to slot A, zeroes them and loads showed the bug: before the fix every stat
came back 0 (brave, luck, kind, wealth, hunger, fatigue, daynight); after it, all came back.
What changed:
- `save_misc` (`fmain.c`) saves the variables of the old 80-byte block one by one by name, in
  the original order, from `map_x` to `pad7`; `cheat1`, `cheat2` and `show_ending` are left
  out. `save_anix` saves `anix`, `anix2` and `mdex` the same way.
- A save starts with the tag `FTASAVE2`. A file without it (an old-format save, or anything
  else) is refused before anything is loaded, with "ERROR: Not a saved game this version can
  load." Tested with a text file: the game refused it and left the stats alone. Saves made
  before the fix can't be loaded, which is right, since they never held the stats.
- On load, `anix` and `anix2` are clamped to 20, `mdex` to 0–5, and each `mapobs[i]` to the
  room in its list (`ob_room`, from the lists' sizes), so a damaged file can't overrun them.
- An error in `saveload` now sticks, and nothing more is read or written after it, so a short
  file can't feed garbage counts to the reads that follow. A short read at the end of a file,
  which leaves `errno` at 0, now counts as an error.
Still as before: the arrays (`anim_list`, the objects, the extents, the missiles) are written
as raw structs in native byte order, so a save moves only between builds with the same struct
layout and byte order. That is fine on the Mac and on Apple TV (both little-endian ARM).

### Error handling

- **Asserts trap.** `ASSERT` calls `__builtin_debugtrap()` (`amigaos.h:53`). Outside a
  debugger, that kills the game with SIGTRAP. `witch_fx` opens with `ASSERT(0)`
  (`fmain2.c:1357`) and is called whenever the witch is on screen (`fmain.c:2677`, `:3326`),
  so meeting the witch should crash a normal run. **Confirmed and fixed** (11 November 2026):
  a scratch build that called `witch_fx` once play had started died with SIGTRAP (exit 133);
  the `ASSERT(0)` became a one-off log line and the same test ran on. (The beam is now drawn,
  and the log line is gone: see item 2.) **The macros themselves are fixed too** (11 November 2026, with the next
  bullet): `ASSERT` and `CHECK` now break only when a debugger is attached
  (`fta_debugger_attached`, `amigaos.c`, which asks the kernel for `P_TRACED`). Outside one, a
  failed `ASSERT` is logged and the game carries on; a failed `CHECK` (reading the game's files)
  is logged, says what failed on stderr and quits with exit code 1, where it used to crash.
  Tested in a small harness: `ASSERT` carried on and `CHECK` quit with 1 in a normal run, and
  under lldb `ASSERT` stopped at its line.
- **Release builds don't compile.** With `-DNDEBUG`, `ASSERT` becomes `#define ASSERT() (void)`,
  a macro with no parameters, and every `ASSERT(x)` is an error (tried: `amigaos.c:88`).
  Removing `FTA_LOG` breaks `RUNLOG`/`RUNLOGF` in the same way (`amigaos.c:19`). And since the
  test is `#if defined(FTA_LOG)`, setting it to 0 doesn't turn logging off. **Fixed** (11
  November 2026): the off forms take their arguments and only type-check them, and logging is
  `#if FTA_LOG`, so `-DFTA_LOG=0` turns it off. `-DNDEBUG`, `-DFTA_LOG=0` and both together now
  compile and link with `-Werror`, and the build with both ran a minute headless. Its log falls
  from about 6,300 lines to 1,900: the rest is `DPRINT`/`DPRINTF` and direct prints, which
  item 8 (logging levels) is for.
- **Unchecked I/O.** `OpenFont` ignored `fread` results and leaked the font when the picture
  failed to load (`amigaos.c:191–235`). `make_yuv` didn't check `malloc` (`xbr.c:27`). **Fixed**
  (11 November 2026, item 10).
  `open_all` returns numeric codes for `do_error` (`fsubs.c:1943`), which is the original's way
  and fine.
- **A buffer overrun in the logging helper.** `c_string` (`sdlsubs.c:112`) clamps its length to
  253 characters of a 256-byte static buffer, but each control character expands to four
  (`\x1b`), so a long string of them runs past the end. It's only used for log text, but it's a
  real overrun in modern code. **Fixed** (11 November 2026): the buffer is now checked as it
  fills, and a string cut short ends with " ...". Tested under ASan beside the old version: 300
  escape characters overflowed the old buffer and fit in the new (254 characters), and everyday
  strings come out exactly as before.
- **Silent limits.** `hires_record` drops painted frames beyond `MAX_DRAWS` (96 per page, now 352,
  `hires.c:399`) and `kind_index` drops kinds beyond `MAX_KINDS` (48, `paintmap.c:71`) without a
  word in the log. **`hires_record` fixed** (11 November 2026): past `MAX_DRAWS`, or for a
  record larger than `MAX_W` x `MAX_H` (64 x 64), it now logs a "!!!" line once a run and says
  what isn't drawn (a painted figure has no pixels in the page, so a dropped one is missing from
  the screen). `tests/limits.c` (`make test`) records 100 (now 360) sprites on a page twice over and two
  oversized ones, and checks each limit is logged exactly once. `paintmap.c`'s `MAX_KINDS`, and
  its `MAX_RULES` (256 lines of `kinds.txt`, `:147`), belong to the other session's map code,
  which logs them the same way (its own change, committed with its map work): each once a run,
  naming the first kind or line left out. Tested there in a scratch build with the limits
  lowered (`MAX_KINDS` 30, `MAX_RULES` 100): each line appeared once. `kinds.txt` now has 41
  kinds and 207 lines, against limits of 48 and 256.

### Logging cost

`FTA_LOG` is on in every build. `RUNLOGF` writes to the log and to stdout, and flushes the file,
on every call; several hot routines log every call (`newx`/`newy`, `fsubs.c:1711`, `:1749`,
`rand*`, `pagechange`, per-frame render lines). A one-minute run writes about 150 KB; the log in
`logs/` from a longer session is 1.6 MB. **Fixed** (11 November 2026, item 8): log levels, one
copy, a flush a frame.

### Memory leaks

I went through every allocation in the C files (`malloc`, `calloc`, `AllocMem`, `IMG_Load`,
`SDL_Create*`, `SDL_ConvertSurfaceFormat`, `fopen`) and then measured, in a scratch build, with
macOS's `leaks`, `heap` and `malloc_history` (how, below). Two leaks matter. Both grow while the
game is played, and **neither shows up as a leak in `leaks`**, which is the most important thing
to know before setting up a routine check. **Both are now fixed** (11 November 2026: the cursor
in `5a19049`, the shape sheets in `fa25b12`); the line numbers below are from before the fixes.

**1. A cursor per frame, twice (serious).** `sdl_update_cursor` (`sdlsubs.c:259`) makes a new
colour cursor from the pointer sprite and never frees the old one. It is called from
`sdl_endframe` (`:271`) and again from `sdl_drawframe` (`:352`), so two cursors a frame, with
nothing having changed. Measured in a real window (painted art): the count of live `NSCursor`
objects went 370, 430, 1,136 at 20, 50 and 80 seconds in one run and 2,254, 3,656 at 90 and
150 seconds in another, two for every frame drawn. Between 90 and 150 seconds, in play with no input, 1,402 cursors were made; the
malloc heap grew by 1.0 MB (about 700 bytes and nine objects per cursor: an `NSCursor`,
`NSImage`, `NSBitmapImageRep`, two dictionaries and SDL's own records) and the physical
footprint by 20 MB, from 221 to 241 MB. A second run with `vmmap` over the same minute shows
where the rest goes: CoreGraphics image regions grew from 481 to 951 (45 to 80 MB of address
space), which is the cursors' image data, held outside malloc; that run's footprint grew
38 MB. At these rates an hour's play costs one to two gigabytes. Headless runs don't show it
at all: the dummy video driver has no cursors, so `SDL_CreateColorCursor` fails and allocates
nothing. On tvOS it goes entirely (APPLE-TV.md).

**Fixed** (`5a19049`): `sdl_update_cursor` now builds a cursor only when there is none or its
four colours change, and frees the one it replaces; `ChangeSprite` (`amigaos.c`) frees the
cursor when the sprite itself changes, so the next update builds a new one. Measured the same
way in a window: live `NSCursor` objects stayed at 4 at 90 and 150 seconds (3,656 before), the
heap's block count was flat (54,001 then 53,988) and the footprint didn't grow.

**2. A shape sheet per load (serious over a long game).** `read_shapes` (`fmain2.c:1088`)
stores a freshly decoded PNG in `seq_list[slot].surface` without freeing the sheet already
there. It runs for five sheets in `shape_read` (on every revive, `fmain.c:4112`, and after
loading a game, `fmain2.c:2079`), for each new kind of enemy (`load_actors`, `fmain.c:3872`),
for a carrier (`fmain.c:3988`) and whenever a different set figure comes near
(`fmain2.c:1772`). Measured with a hook in the scratch copy that calls `shape_read` every 25
frames: 53 extra calls left 3,181 live allocations, 7.9 MB, all under `read_shapes` →
`load_indexed_png` → `IMG_LoadPNG`: about 150 KB per `shape_read`, 30 KB a sheet. The same in
original art (`hires_enabled` off, `-pixelmap`). In ordinary play that's tens of kilobytes per
encounter or set figure, so megabytes over an evening rather than gigabytes, but it never stops.
The fix needs care, because the old pointer is still used as a key: `hires_attach` stores it in
`sets[i].sheet` (`hires.c:368`), and `hires_frame` and `hires_draw` compare against it. Freeing
the sheet leaves those keys dangling, and a new surface at the same address would pick up the
wrong painted frames.

**Fixed** (`fa25b12`) the simpler way: `read_shapes` decodes each of the 18 sheet files
(`cfiles`, `fmain2.c:852`) once and keeps it, so a later load reuses it. Nothing is freed, so
`hires.c`'s keys and a shape being drawn can't be left dangling, and the PNG isn't decoded
again. All 18 together take under 3 MB. Measured with a hook that loads the objects sheet 50
extra times: the 32 KB blocks holding copies of it went from 51 to 1, and the heap held 600
fewer blocks (7,328 against 7,928).

**Why `leaks` reports nothing.** In every run `leaks` found no leaks in the game's or SDL's
code: zero headless, and in a window 288 leaks (18.4 KB) that are all AppKit's own
(`NSXPCConnection` cycles from a system service) and didn't grow. The cursors stay on SDL's
cursor list until `SDL_Quit`, and the old sheets are, I believe, still referenced from SDL3's
table of valid objects (sdl2-compat runs on SDL3, which registers every surface it makes). *That
last part is from what I know of SDL3, not checked in its source*, but it fits: `heap` shows the
objects growing while `leaks` calls them reachable. **So the check has to be growth over time,
not `leaks` alone.**

**One-off allocations (harmless).** Everything else is made once and kept for the life of the
process, or kept in a cache with a fixed bound:

- `open_all` (`fmain.c:809–1016`): 13 `AllocMem` blocks, 283 KB live. `close_all`
  (`fmain.c:1038`) frees most of them, but not `bmask_mem`, the two `backsave`s or the two
  `shape_queue`s (`fmain.c:953–962`), nor `vp_title.ColorMap` (`:925`); and it frees
  `bm_page1`'s block (`:1118`) without first freeing the seven SDL surfaces `InitBitMap` gave
  `bm_page1` … `bm2_source`, `pagea` and `pageb` (`:886–895`). `close_all` only runs from
  `quit_all` (`fmain.c:3714`); the usual way out (closing the window, SIGTERM) is `sdl_exit`
  from `sdl_endframe`, which frees none of this. Exit-time only, and the OS takes it back.
- Caches, never freed, bounded: the painted ground tiles (`paintmap.c:304`, at most 17 × 64
  tiles of 32 KB), the painted frame sheets (`hires.c:372`, one per set), painted letters
  (`hires.c:938`), the smoothing buffers (`sdlsubs.c:315–318`, remade only when the size
  changes) and `xbr.c`'s `yuv_buf` (`:30`).
- `OpenFont` (`amigaos.c:191`) leaked the font and its glyphs if the PNG failed to load, and
  didn't check either `calloc`. Start-up only. **Fixed** (11 November 2026, item 10).

**Freed properly, error paths included:** `load_indexed_png` (`sdlsubs.c:877–921`),
`unpack_png`, screenshots (`:472–477`), the PNG export routines, `hires.c`'s painted pages
(`load_painted`, `hires_page_load`, `free_shadow`) and recolouring buffers (`:1325–1392`),
`paintmap.c`'s textures, `InitBitMap` and `ChangeSprite` (both free the surface they replace,
`amigaos.c:110`, `:172`), `image_surface[]` on region change (`fmain.c:5352`), and every
`fopen` (`kinds.txt`, saves, `game/songs`, `game/v6`; `game/image` stays open until
`FreeDiskIO`, `hdrive.c:56`).

**Per-frame churn, not leaks.** `sdl_drawframe` makes and destroys a texture for each
unsmoothed viewport every frame (`sdlsubs.c:438–440`), and `hires_draw` a surface and a texture
for every painted sprite every frame (`hires.c:455–476`, `:1469–1502`). All freed, but it is
allocation in the hot path; caching those textures is a speed question (and a tvOS one), not a
memory one.

**Unchecked allocations:** `make_yuv` set `yuv_cap` before its `malloc` (`xbr.c:29–30`), so
one failure became a crash on every later frame; the `backsave` and `shape_queue` blocks
(`fmain.c:953–962`) and `OpenFont`'s were used unchecked. **Fixed** (11 November 2026, item
10).

**How it was measured.** A copy of the sources built in a scratch directory with Apple clang 21
and the Makefile's flags (without `-Werror`), each run in its own directory with symlinks to
`assets/` and `game/`, under `MallocStackLogging=1`, with `leaks <pid>` and `heap -s <pid>` at
intervals and `malloc_history <pid> -allBySize` at the end. Runs: headless painted for 75 s
(581 frames, opening into play); headless with the `shape_read` hook, painted and original art,
160 s (about 1,800 and 2,900 frames, 54 and 97 calls); the plain game in a real window for
80 and 150 s, and once more with `vmmap --summary`; and `leaks --atExit -- ./fta` headless,
stopped with SIGTERM after a minute, which exits through `sdl_exit` and reported 0 leaks with
51 MB still allocated. There is no switch for the art mode, so for the original-art run the scratch
copy had `hires_enabled = 0` and was started with `-pixelmap`. **ASan's leak checker can't be
used here:** Apple clang on arm64 says `detect_leaks is not supported on this platform`, tried
on a five-line program. I haven't tried Homebrew's LLVM, which isn't installed.

### Duplicated and dead code

- **Two versions of several loaders** behind `ORIGINAL_MAP_DATA` / `ORIGINAL_OBJECT_DATA`
  (`load_new_region` at `fmain.c:5149` and `:5291`; `shape_read`/`read_shapes` at
  `fmain2.c:982` and `:1043`). Both switches are 0, and with them set to 1 `fmain.c` no longer
  compiles (3 errors). Those branches have rotted. Either delete them or note that they are
  frozen history. **Deleted** (12 November 2026, item 13): with the object switch on, `fmain.c`
  didn't compile; with the map switch on, the game didn't link. The four `SAVE_*` switches that
  exported the 1987 data as today's PNG and `.bin` assets went too, as they only ran with the
  original data loaded; git keeps them if the assets ever need making again. 382 lines, removed
  with `unifdef`, so nothing else changed: each file, preprocessed before and after, is the same
  apart from line numbers.
- **Six `#if 0` blocks** (`fmain.c:1104`, `:1165`, `:1491` copy protection; one each in
  `fmain2.c`, `fsubs.c`, `sdlsubs.c`), plus the `SAVE_*` asset-export switches in `ftale.h`.
  These are harmless and documented by their comments.
- **Commented-out Amiga OS calls** (disk I/O in `hdrive.c`, layers in `witch_fx`). They show
  what the original did, so keep them.
- **Duplication in the modern code**: `RUNLOG`, `DPRINTF` and `ASSERT`/`CHECK` each print the
  same text twice, to the file and to stdout; several near-identical PNG export routines
  (`save_png_1bpp_asset`, `save_png_5bpp_asset`, `sdlsubs.c:1117`, `:1161`; **deleted** 14 November
  2026 with `save_raw_asset`, item 21: nothing called them once the `SAVE_*` switches went); the 190-entry
  `sets[]` table in `hires.c` was data written as code, and accounted for 163 of the code's lines
  over the 100-column limit. **Fixed** (14 November 2026): it is read from the file names (item 14).

### Deviations from the original already in the port

Where the port plays differently from 1987 on purpose, so each one is chosen rather than
accidental. Collected on 12 November 2026 from the code's comments, the git history and this
file, and each checked against the code. "Who" is who made the change; "test" is what fails if
it is undone. Three are marked **to decide**: they were never chosen by Paul.

**In play**

| What 1987 did | What the port does | Where | Who | Test |
| --- | --- | --- | --- | --- |
| The cheat keys (`cheat1`: Ctrl+arrows jump the hero, `R` rescue, `B`, `.`, `=`, F8, F9) worked only if `cheat1` was set, which nothing in the game did: it was off at the start and came back only from a hand-edited saved game | **Holding Ctrl turns them on**, for any player | `set_cheat_keys`, `sdlsubs.c` | Xark-era port; **to decide** before a release (a player can jump anywhere) | the E2E scripts that jump (fight, regions, witch, dungeon, leaks) |
| no `cheat2` | Holding Alt (Option), or starting with `-f`, skips the game's pauses (`Delay`); it would also skip the security questions, which are off anyway | `set_cheat_keys`; `Delay`, `amigaos.c`; `main` | Xark-era port | none |
| The security questions (copy protection) after the title | Switched off (`#if 0`; the code is kept) | `main`, `fmain.c`, before play starts (`copy_protect_junk`, `fmain2.c`) | port (c8b03cf) | every E2E script starts play without them |
| The fire button on the joystick (CIA-A port A, bit 7) | Read as never pressed; fight with `0`, the right mouse button or a pad | `pia` in `main`, `fmain.c` | Xark-era port; the pad (`pad.c`) gives keys instead | none (no Amiga port to read) |
| A forced line break (13) in a message lost the next line's first character | Kept: six speeches read whole | `extract`, `fmain2.c` | Paul, 12 November 2026 | unit test 10 (`tests/text.c`) |
| `ft_rand` was the 1987 generator (`seed1 * 45821 + 1`, rotated right 6, `asm_68k/fsubs.asm:296`; the original's notes say "Need to initialize random number generator") | The C library's generator from its default seed, with its own state (`rand_r`, so no other code draws from it): fixed per C library, but not the Amiga's sequence | `ft_rand`, `fsubs.c` | Xark-era port; switching to the 1987 one is **Paul's to decide** | unit test 6 (`tests/random.c`), every E2E golden |
| `an->state == STILL;` for a dead figure's frame 7: a comparison, so a no-op | An assignment: the figure is set to `STILL` | `main`, `fmain.c` ("Fixme original; bug?") | Xark-era port; **to decide** whether 1987's no-op was the intended behaviour | none directly |

**Saved games**

| What 1987 did | What the port does | Where | Who | Test |
| --- | --- | --- | --- | --- |
| Saved 80 bytes from `&map_x`, trusting the compiler to keep the globals in source order (on the Amiga it did); the file `df1:A.faery` | Each variable saved by name in the 1987 order, with a format tag; `cheat1`, `cheat2` and `show_ending` left out; files `.faery_tale_A.save` and so on beside the game. Saves from before the fix are refused | `savegame`, `saved_misc`, `fmain.c` | port (fa01476) | unit test 14 (`tests/save.c`), E2E save |
| A damaged file loaded what it could | A load is all or nothing: a damaged or short file leaves the game as it was | `savegame`, `saveload` | port (10a9ce4) | unit test 14 |

**Apple TV only** (on the `appletv` branch, not this one; sent by the session working there on
12 November 2026, each one asked for by Paul)

| What 1987 did | What the Apple TV build does | Where | Test |
| --- | --- | --- | --- |
| No suspend save: leaving lost the game unless it was saved in a slot | Going to the background saves the game at the top of the next turn (`.faery_tale_suspend.save`); the next start skips the opening, resumes it ("Game resumed.") and removes the file | `suspend_save`, `resume_suspended`, `suspended_game_waiting`, `skipint` (`fmain2.c`); `suspend_wanted` in `main` (`fmain.c`); `app_event`, `background_frame` (`sdlsubs.c`) | `tests/e2e/suspend.txt` (and `.2`, `.3`), on the Mac and in the Simulator |
| `revive(TRUE)` always showed the brother's placard ("Julian started the journey…") | Skipped when a suspend save is about to be resumed | `brother_placard` (moved out of `revive`), gated by `resuming_start` in `main` (`fmain.c`) | `tests/e2e/suspend.2.txt` (the resume at frame 108) |
| Each run started with Music and Sound on, and the opening music always played | Both kept between runs (`.faery_tale_settings`, written when changed); the opening music plays only with Music on | `prefs_save`, `prefs_load` (`prefs_kept` only on tvOS), `do_option`, `main` (`fmain.c`) | `tests/save.c`, section 6 |
| Saves were files on disk | The same format, kept in `NSUserDefaults` | `store.h`, `store_tvos.m`; `savegame` through `store_put` and `store_get` (`fmain2.c`) | `tests/e2e/save.txt` in the Simulator (`appletv/build.sh test`) |
| No such control | The remote's Menu goes to the Home screen during the opening or while paused (in play it opens the inventory); uncommitted there on 12 November 2026 | `menu_goes_home` (`fmain.c`); `remote_press`, `menu_home_follow` (`sdlsubs.c`); `tvos_scene.m` | `appletv/menu.txt`, `appletv/golden/menu` |
| Joystick and keyboard | Siri Remote: the touch surface or arrows walk, a held click fights, Play/Pause is Space (pause; skips the opening), Menu is the inventory (`I`) | `remote_button`, `remote_axis` (`pad.c`); `remote_press_for_key`, `remote_controller_button` (`sdlsubs.c`) | `tests/input.c`; `appletv/remote.txt` (must equal the walk script's golden) |

Two of these reach the Mac once `appletv` is merged back: `resume_suspended` runs there too, so a
`.faery_tale_suspend.save` in the game folder is resumed, skipping the opening and the placard
(on the Mac only the test driver's `background` step makes that file); and the game pad mapping
(`pad_button`, `pad_axis`, `pad.c`, already on this branch) adds an input without changing play
(`tests/input.c`, `tests/e2e/pad.txt`).

**Added, with no 1987 counterpart** (switchable; the keys are in `KEYS.md`)

- The painted art: painted figures, the painted map (on by default; `-pixelmap` for the 1987
  map), the painted letters on the title and placards, the witch's painted beam. F10 turns the
  painted art off.
- The smoothing filter on the play area (2xBR, on by default; F12).
- The Settings window (⌘,), a screenshot key (`` ` ``), Ctrl+C or Ctrl+Esc to quit, game pads,
  and `-ending` to play the ending at once.

**Not translated, until 12 November 2026** (found that day while writing script 12; departures
by omission, never chosen, and both **translated** the same day at Paul's request):
`set_course` (`fmain2.c`), the routine that turns a creature toward or away from a target
before it moves, logged "STUB" and did nothing, so pursuing, shooting, seeking and backing off
creatures kept whatever direction they had (`do_tactic`), the witch never turned to face the
hero, carriers didn't steer and riding the swan didn't steer (`set_course(0, ..., 6)`); and
`bigdraw` (`fsubs.c`), the Bird Totem's map, drew nothing. Both had been 68000 assembler only
in comments. (`make_mask`, the third stub, has no caller; the stub went on 15 November 2026, item 29.) Items 16 and 17 in section 2.
The inventory screen (Items, List: `do_option`) also drew nothing, until 12 November 2026: the
1987 lines that pointed `pagea`'s planes at the objects sheet were commented out with a TODO and
nothing took their place, so it copied from an empty bitmap onto the cleared page. **Drawn** the
same day, at Paul's request (item 18 in section 2).

**Fixes that keep 1987's behaviour, not departures** (listed so they aren't mistaken for one):
`cycle` kept between passes of the main loop (the Amiga compiler happened to keep it; `bfebdcb`);
`newx`/`newy` ignoring negative directions and `map_adjust`'s shifts, as the assembler did;
big-endian reads at any alignment; `saveload` treating 0 bytes moved as success, as AmigaDOS
did; the menu keys no longer reading past `letter_list`; `-fsigned-char`, as on the Amiga; the
witch no longer stopping the game on an `ASSERT` the port had added, and her beam drawn as 1987
drew it; the sound thread's own copy of the instruments (`gdriver.c`, the same music).

### The build

- One debug configuration: `-g -O0` with `-Werror`, `-O2` only for `xbr.o` and `paintmap.o`.
  There is no release target (a build with `-DNDEBUG` compiles now, but nothing makes one).
  **Done** (11 November 2026): `make release` builds `build/release/fta` at `-O2 -DNDEBUG
  -Werror`; the three e2e scripts match their golden state run against it.
- **No dependency tracking.** `$(OBJS): $(INCS)` rebuilds everything when any header changes.
  It's correct but slow; `-MMD -MP` would be precise. **Done** (11 November 2026): each object
  has its `.d`, so touching `hires.h` rebuilds the 7 files that include it, not all 13.
- **Objects and `fta` are built in the repo root.** With several sessions running `make` in
  the same folder at once, as now, two builds can write the same `.o` together. A `build/`
  directory per configuration avoids that. **Done:** objects go to `build/debug/` (`make`) and
  `build/asan/` (`make asan`); `fta` stays in the root, where `tests/leaks.sh` and the habit
  of running `./fta` expect it. The code of `fta` came out the same (`otool -tV` matched).
- `SRCS = $(wildcard *.c)` links every `.c` in the root into the game, so test sources must live
  elsewhere (`tests/`).
- `make debug` runs `killall -9 fta`, which also kills a game another session is running.
  **Removed.**
- `-Werror` with whatever compiler is installed means a compiler update can break the build.
  Under ASan, Apple's headers mark `sprintf` deprecated, so an ASan build with `-Werror` fails
  on the 16 `sprintf` calls (`fmain.c:5304` and others). **Fixed** (11 November 2026): the 15
  calls that write into arrays (`fmain.c` 12, `fmain2.c` 3) are `snprintf(buf, sizeof(buf), ...)`,
  and the ASan build is back to `-Werror`, with no warnings.
- The utility tools in `utility/sprites/*.c` are built ad hoc by their shell scripts; all seven
  are warning-free at `-Wall -Wextra -Wshadow`.
- **Objective-C, for the Mac's own windows** (added 11 November 2026). The Settings window
  (`settings.m`, ⌘,) is native Cocoa, so the build compiles `*.m` as well as `*.c` (with
  `-fobjc-arc`, the same warnings and `-Werror`, and `-Wstrict-prototypes` as a modern file),
  links `-framework Cocoa`, and `make analyze` covers it. This ties the build to the Mac; a
  port elsewhere would need a stub `settings.c` with empty `settings_init` and
  `settings_show`. Both return at once when there is no `NSApp`; `make check` passes with it,
  e2e scripts included. Its Keys table is made from `KEYS.md` when the game is built
  (`utility/keys_table.awk`, item 30), and unit test 15 runs it.

## 2. Improvements, riskiest first

Effort: S is under an hour, M is a few hours, L is a day or more. "Risk" is the risk of the
change itself.

| # | Problem | Layer | Effort | Risk | Test first |
| --- | --- | --- | --- | --- | --- |
| 1 | ~~Saves restore the wrong variables, and trust counts from the file (`fmain2.c:2028–2047`)~~ **Fixed** (11 November 2026) | original call site, modern save format | M | low | E2E save round trip with a state dump |
| 2 | ~~`witch_fx`'s `ASSERT(0)` traps outside a debugger (`fmain2.c:1357`)~~ **Fixed** (11 November 2026) | original | S | none | E2E run with the witch on screen, or call `witch_fx` in a harness |
| 3 | ~~`c_string` overrun (`sdlsubs.c:112`)~~ **Fixed** (11 November 2026) | modern | S | none | unit test under ASan |
| 4 | ~~`char` signedness: add `-fsigned-char`~~ **Done** (11 November 2026) | build | S | none on the Mac | `-funsigned-char` warnings disappear; smoke run unchanged |
| 5 | ~~`ASSERT`/`RUNLOG` macros break `NDEBUG` and no-log builds; `ASSERT` traps in normal play~~ **Fixed** (11 November 2026) | modern (`amigaos.h`) | S | low | builds with `-DNDEBUG` and without `FTA_LOG` compile; smoke run |
| 6 | ~~Misaligned big-endian reads (`fmain.c:1158`, `amigaos.c:118`, `gdriver.c:806`)~~ **Fixed** (11 November 2026) | original and shim | S | low | log of sample sizes and track lengths identical before and after; UBSan clean |
| 7 | ~~`newx`/`newy` index `xdir[dir]` for negative `dir`; the assembler's unsigned byte compare would return unchanged (`fsubs.c:1703`, `:1739`)~~ **Fixed** (11 November 2026) | original | S | low | table test against a model of the assembler |
| 8 | ~~Logging on every call, flushed, to two places~~ **Fixed** (11 November 2026) | modern | M | low | log-text comparison in E2E still works at the chosen level |
| 9 | ~~Leaks: two cursors a frame (`sdlsubs.c:259`), a shape sheet per load (`fmain2.c:1088`, with `hires.c`'s sheet keys)~~ **Fixed** (`5a19049`, `fa25b12`) | modern; original call site | S, M | none, low | `make leaks` in a window: `NSCursor` count flat, no growth under `read_shapes` |
| 10 | ~~Unchecked `fread`/`malloc` in `OpenFont`, `read_score`, `xbr`~~ **Fixed** (11 November 2026) | shim, modern | S | none | start-up with a truncated font file in a test directory |
| 11 | ~~Build: `build/` dirs, `-MMD`, release, `asan`, `analyze`, `test` targets; no `killall`~~ **Done** (11 November 2026; see "The build") | build | M | none | `make`, `make test` |
| 12 | ~~`sdl_pump` takes one event per call~~ **Fixed** (11 November 2026) | modern | S | low | E2E smoke (already in APPLE-TV.md) |
| 13 | ~~Rotten `ORIGINAL_*` branches~~ **Deleted** (12 November 2026) | original (dead) | S | none | build |
| 14 | ~~`hires.c`'s `sets[]` as a data file or generated from file names~~ **Done** (14 November 2026): read from the painted strips' file names | modern | M | medium (other sessions edit it daily) | painted-mode smoke run; wait until the painting settles |
| 15 | ~~Split `sdl_pump`, `paintmap_compose`, `hires_draw` into smaller functions~~ **Done** (`sdl_pump` 12 November 2026; `paintmap_compose` and `hires_draw` 13 November, pinned by `E2E_SHOTS`: every painted screenshot of all 29 scripts byte-identical before and after) | modern | M | low | E2E screenshots in both art modes |
| 16 | ~~`set_course` is an empty stub (`fmain2.c:213`)~~ **Translated** (12 November 2026); as a stub, creatures never turned toward or away from the hero, the witch never faced him, carriers didn't steer, riding the swan didn't steer | original (untranslated assembler) | M | high: every fight's play changes, so the e2e goldens with enemies are recorded anew | a unit test against a model of the assembler (`fmain2.c:47–211`, its comments), as for `newx` |
| 17 | ~~`bigdraw` is an empty stub (`fsubs.c:1328`): the Bird Totem's map isn't drawn~~ **Translated** (12 November 2026) | original (untranslated assembler) | M | low | a picture of the totem's view (script 12) |
| 18 | ~~The inventory screen (`do_option`, ITEMS 5) draws no items: the 1987 plane pointers were commented out ("TODO: object images")~~ **Drawn** (12 November 2026), from the objects sheet already loaded, and as painted frames with the painted art | original (unported) | S | low | a picture of every item (script 13) |
| 19 | ~~`Text` ignores the draw mode: JAM1 text is drawn as JAM2, so the totem map's "+" is a black square~~ **Fixed** (12 November 2026) | shim | S | low | the totem picture (script 12) |
| 20 | ~~The status line's figures keep bits of the old ones when they change (Lck, Vit, Wlth after a brother's death; Wlth in the shop)~~ **Fixed** (13 November 2026) | shim, translation | S | low | the ghost pictures (script 19) |
| 21 | ~~The modern files without `-Wshadow` and `-Wcast-align`, and dead export code~~ **Done** (14 November 2026) | modern | S | none | disassembly compared; painted screenshots |
| 22 | ~~No formatting check: `.clang-format` exists, but nothing runs it~~ **Done** (14 November 2026) | tooling | S | none | a bad change fails `make format-check`; disassembly unchanged |
| 23 | ~~The next four long modern functions (`testdrive_frame`, `hires_page_load`, `draw_following`, `sdl_drawframe`)~~ **Done** (14 November 2026) | modern | M | low | painted screenshots; golden states |
| 24 | ~~The map's kinds list is kept twice (`utility/sprites/mapkinds.txt` and `assets/hires/map/kinds.txt`) with nothing to say when they differ; a step of the art pipeline lived only in a scratch folder~~ **Done** (15 November 2026) | tooling | S | none | a deliberate difference fails `tests/check.sh` |
| 25 | ~~Nothing compares the painted map: e2e pictures are compared with the 1987 art only~~ **Done** (15 November 2026) | tests | M | none | a change to the map's grain fails it; drawing no painted figures doesn't |
| 26 | ~~Fixes made on the appletv branch that the Mac needs too: the painted map and 2xBR on one core; the inventory blank after an art switch~~ **Done** (15 November 2026) | modern | M | low | script 29's sums unchanged; script 30 fails without the fix |
| 27 | ~~On a screen that isn't 60 Hz the game runs at the screen's rate: faster at 120 or 144 Hz, slower at 50~~ **Done** (15 November 2026) | modern | S | low | at 60 Hz the turns keep vsync's time; `tests/pace.c` at 30 to 144 Hz |
| 28 | ~~What the fifth coverage run found: dead code in `paint_ground`; pacing and a pad's coming and going never run in the game; a pad pulled out the second time never let go~~ **Done** (15 November 2026) | tests | M | low | script 32 fails without the fix; script 29's sums unchanged |
| 29 | ~~Port-layer functions nothing calls: three disk-I/O stubs, `make_mask`'s stub, two surface dumpers behind `FLIPSPAM 0`~~ **Done** (15 November 2026) | modern | S | none | the build, `make test`, `make e2e` |
| 30 | ~~The list of keys kept twice, in `KEYS.md` and the Settings window's table (`settings.m`), with nothing to say when they differ; `settings.m` never run in a test~~ **Done** (15 November 2026) | modern, tooling | M | low | unit test 15 (`tests/settings.m`); the window looked at |
| 31 | ~~No test presses a real key: the driver's keys skip SDL, so the port's own keys (F10, F12, the screenshot key, Ctrl+C) and the key table never run in a script~~ **Done** (15 November 2026) | tests | S | none | script 33 fails with `port_key` or Ctrl+C broken |
| 32 | ~~The modern files without six more warnings: floats cut to whole numbers, commas joining statements, arithmetic on `void *`, and three more~~ **Done** (15 November 2026) | modern | S | none | painted screenshots of every script byte-identical |
| 33 | ~~The 1987 files held to none of the stricter warnings, though five of them find nothing there~~ **Done** (15 November 2026) | build | S | none | every configuration builds with `-Werror` |

Notes on the top items:

**1. Saves. Fixed** on 11 November 2026, more simply than planned here: rather than a new
`struct save_state`, `save_misc` and `save_anix` save each variable by name through the existing
`saveload`, after a format tag, with the counts clamped on load (details under "Saved games"
in section 1). The variables stay where they are, so no game code changed. Old saves are
refused. Still open: integers in a fixed byte order, if a save is ever to move to a machine
with a different byte order.

**2. The witch. Fixed:** `ASSERT(0)` is now a one-off log line. The rest of `witch_fx` is a
partly done translation (`TODO: Complement rectangle`): it works out where the hero is against
the beam's two edges (`s1`, `s2`), which the main loop uses to hurt him when he stands in it
within 100 pixels of her (`fmain.c:3327`), but it drew nothing, so the beam that hurt him was
invisible.

**The beam is drawn** (11 November 2026). The wedge is the original's: corners from
`witchpoints` for the directions either side of `witchdir`, 10 to 100 pixels out, about 11
degrees wide. In original art `witch_fx` complements it into the page, as the Amiga's
`COMPLEMENT` area fill did: every pixel inside, edges included, has its five bitplanes inverted
(`^ 31`), clipped to the map's 19 x 6 tiles, the layer the original made. The main loop's "undo
witch fx" call is now `witch_fx_undo`, which complements the same wedge again, so the page is
as it was before it scrolls; each page remembers whether its wedge went in (`wdrawn` in `struct
fpage`), so the undo never inverts a page that wasn't. In painted art (F10) the page is left
alone and `hires_draw` lays one of the other session's two paintings
(`assets/hires/witch_beam_1.png`, `_2.png`) over it, turned about the witch to the wedge's
middle direction, clipped the same way, alternating every 120 ms so it flickers, premultiplied
(SDL's additive blend if a renderer can't do that). It's drawn before the painted figures,
which stay over it as the original's figures did; figures still in pixels are in the page
under it. Both calls still work out `s1` and `s2` as before, so the hurting is unchanged.

Checked in a scratch harness linked with the game's objects: in original art, all 140
directions from -70 to 69, and wedges clipped at each edge and corner, come off again exactly
(the page byte for byte as before). In painted art the page is untouched and the painting, drawn
by Metal, lines up with the original wedge's corners at four directions. Seen with the witch
herself in the game since 12 November 2026: script 7 (`tests/e2e/witch.txt`) takes Julian to
her and shows the beam drawn as it drains him.

**6 and 7.** Both are in the original code but don't change defined behaviour: a
`read_be32(const uint8_t *)` helper gives the same values (item 6, now fixed: the sample lengths
were compared before and after), and `(uint8_t)dir <= 7` is what `cmp.b #7,d2; bhi` tests.

**7. Fixed** on 11 November 2026, test first. `newx` and `newy` now take the direction's low
byte, `uint8_t d = (uint8_t)dir`, and move only when `d <= 7`, as `cmp.b #7,d2; bhi` does; they
index the tables with `d`, so the read stays in bounds. `tests/movement.c` (`make test`) checks
both against a model of the assembler that works on 32-bit registers as the 68000 does
(`add.b`, `muls.w`, `lsr.w #1`, `add.w`, `and.l #$7fff`, `or.w`): directions 0–9, 10, 127, 128,
255, -1, -2, -8 and -128, speeds 0–8, and twelve coordinates with the top bit set and clear,
3888 checks. Before the fix 528 failed, all at negative directions; after it, none. For
directions 0–9, the ones the game passes, nothing changes. A direction whose high byte is set
and low byte is 0–7 isn't modelled: the assembler reads past its table there, and the C moves by
the low byte instead. `make test` links the game's objects in one piece with `ld -r
-unexported_symbol _main`, so the test can have its own `main`; item 11 can fold this into its
`build/test/` layout.

**9. Leaks. Fixed** on 11 November 2026. The cursor leak was the biggest measured fault in the
port (over a gigabyte an hour in a window). `read_shapes` is original code, but the leak was the
port's (the 1987 code loaded into fixed `shape_mem`); keeping each sheet changes nothing the
game can see. `make leaks` (section 5) now keeps them from coming back.

**8. Logging. Fixed** on 11 November 2026. `FTA_LOG_LEVEL` (environment) now sets how much is
written: 0 problems only, 1 events (the default), 2 everything as before. A trace is told from
its format string, the lines that log a call (`"<= newx(...)"`, `"%d <= rand()"`, `"?=
doorfind(...)"`), so none of the 119 call sites changed; the `DPRINT`/`DPRINTF` render lines
are traces too. Below its level a line's arguments aren't evaluated, and none has side effects.
Lines go to the log file only; `FTA_LOG_STDOUT=1` copies them to stdout as well. Failed
`ASSERT`s and `CHECK`s are written at every level, to stderr too, and flushed. The file is
flushed once a frame (in `sdl_endframe`) instead of after every line, so a crash loses at most
that frame's lines, and stdio flushes the rest on exit. If `logs/FTA-gamerun.log` can't be
opened the game logs to stdout and carries on, where it used to refuse to start (APPLE-TV.md
asks for that). Measured over a minute headless, each build in its own folder, stdout to a
file: the old build wrote 7,499 lines (279 KB) to the log and the same again to stdout, in 11.5
s of CPU; the new one at the default level wrote 257 lines (14 KB), no traces and nothing to
stdout, in 11.1 s; at level 2 it wrote 7,304 lines (273 KB, 4,339 traces against the old run's
4,485, over a few frames fewer), also in 11.1 s. So the time saved is small with stdout going
to a file; it's larger when a terminal shows it, which wasn't measured. Nothing in the
repository reads the log's text, so no test changed. (Two copies of the game started in the
same folder write the same `logs/FTA-gamerun.log` and garble it, as they always did; the first
measurement here was spoiled that way, by another session's run.)

**33. Five warnings for every file. Done** on 15 November 2026. The nine flags the modern
files are held to (items 21 and 32), measured on the 1987 files: `-Wshadow` finds 54 (52 a
local named like a global, `i`, `j`, `k`, `an` and the like, which is how the original shares
its state; 2 a local hiding a local in `main`'s loop, `k` at `fmain.c:1943` and `an` at
`:3258`, each a temporary in its own block), `-Wstrict-prototypes` 7 (old-style declarations,
mostly `hdrive.c`), `-Wcomma` 5 (`fsubs.c`, `fmain2.c`) and `-Wmissing-prototypes` 2 (`HVLine`,
`next_strip`). None is a bug, so under the ground rule they stay. The other five find nothing:
`-Wfloat-conversion`, `-Wdouble-promotion`, `-Wshorten-64-to-32`, `-Wpointer-arith` and
`-Wcast-align`. The makefile's `SAFE` now holds every file of the game to those five, so a fix to
the 1987 code can't bring in a float cut to a whole number or a size cut to 32 bits unseen.
No code changed; the debug, release, ASan, ThreadSanitizer and pattern builds compile with
`-Werror`.

**32. Six more warnings for the modern files. Done** on 15 November 2026. Measured one flag at
a time on the modern files; these six found 44 places, and `-Wconversion` and
`-Wsign-conversion` (455, nearly all an `int` into a `short` or a byte on purpose) were left out
as noise. The makefile's `STRICT` flags now add, for `MODERN`: `-Wfloat-conversion` (9: the
window's size, the viewports' rectangles, the mouse position, and a refresh rate tested as a
truth value), `-Wcomma` (16, each two or three assignments joined by commas, now statements),
`-Wpointer-arith` (12, `SDL_Surface` pixels stepped through as `void *`, now `UBYTE *`),
`-Wdouble-promotion` (5), `-Wshorten-64-to-32` (`Text`'s `strlen`) and `-Wmissing-prototypes`
(`sdl_smoothed`, declared by hand in `testdrive.c`, now in `ftale.h`). `pace` and `par` joined
`MODERN`, which had missed them. None was a bug: the window's scale is always 2, so every float
was a whole number; the viewports' scales are now `int`s, and the mouse position keeps its
truncation, said in a cast. Splitting one comma showed a count, `lead` in `hires_draw`'s text,
set and never read since it was written; it's gone. Painted screenshots of every script
(`E2E_SHOTS`) came out byte-identical.

**31. Real key presses in a script. Done** on 15 November 2026. The test driver's `key` and
`tap` steps put the game's key codes straight into its key buffer, so no script ran what a real
keyboard goes through first: `key_down`, `key_up`, the SDL key table (`ft_key_for`), and the
port's own keys in `port_key` (35% of its lines run in the sixth coverage run). F10 or F12 could
have stopped working with every test passing. The driver now has `sdlkey K down|up`, with
`ctrl`, `alt` or `cmd` held, which pushes an SDL key event (K is SDL's name for the key), as
`pad` already did for a pad, and `port FILE`, which writes whether the painted art and smoothing
are on and how many screenshots the run has saved (a new count, `sdl_screenshots_saved`, kept
by `sdl_save_screenshot`). Script 33 (`tests/e2e/keys.txt`) uses them. Checked to fail: with
`port_key` doing nothing, both port files differ; without Ctrl+C the run never ends and the
watchdog stops it.

**30. One list of keys. Done** on 15 November 2026. The Settings window's Keys tab and
`KEYS.md` each held the list of keys, in different words ("change both together", said both),
and nothing compared them; the sixth coverage run also showed `settings.m` as the largest piece
of modern code no test ran (157 of its 160 lines). Now `KEYS.md` is the one list: the makefile
runs `utility/keys_table.awk` over it whenever it changes, making `build/<config>/keys_table.h`,
which `settings.m` includes as its table. Each table in `KEYS.md` becomes a heading (the nearest
`##` or `###` above it) and its rows; the header rows and the text between the tables stay in
the document only, and a row without two cells stops the build. The window now shows the
document's words, which Paul chose over keeping the window's shorter ones: Use and Magic as a
row a key, for instance. Four things only the window had are rows in `KEYS.md` now, not prose:
saving (V and X in the Save menu), Option held, the PlayStation pad's names, and the Game pad
heading's "buttons named as on an Xbox pad". The document's rows are longer, so the window's
cells wrap rather than cut a row short: each row's height is measured from its text at its
column's width (`heightOfRow`), and the rows are made again when a column changes width.
Looked at in a real window, at the top and the bottom of the list. Unit test 15 checks it.

**29. Functions nothing calls, gone. Done** on 15 November 2026, from the fifth coverage run's
list of functions never run. Deleted: `IsReadDiskIO`, `WaitLastDiskIO` and `InvalidLastDiskIO`
(`hdrive.c`: a commented-out line in `fmain.c` names the first; nothing names the others);
`make_mask`'s stub (`fsubs.c`; its assembler stays in the comment above it); and
`print_bitmap_info`, `print_surface_info` and the `FLIPSPAM` blocks in `sdlsubs.c`, debug dumps
switched off by `#define FLIPSPAM 0`. Kept, though they never run in the tests: `load_next` and
the disk checks it calls (1987 code, reached on a region change mid-scroll, `MAP_FLUX`);
`copy_protect_junk`, `cursor` and `question` (the copy protection, as before); `draw_sprite`
(`hires.c`: a figure without a painting drawn over one with, which no figure in the tests is).

**28. The fifth coverage run's gaps. Done** on 15 November 2026: see the fifth run under
`make coverage` (section 5). The dead branch in `paint_ground` is gone, scripts 31 and 32 run
pacing and a pad's coming and going in the game, and the second fixed a pad pulled out mid-walk
from the second time on, which left Julian walking (the pad kept by its device index, not its
instance, as the appletv branch already did).

**27. Turns at 60 a second on any screen. Done** on 15 November 2026. The Mac kept time by
vsync alone, so on a 120 or 144 Hz screen the game ran two or more times too fast, and at 50 Hz
a sixth too slow. The appletv branch's `pace.c` keeps the turns by the clock instead, but it
guessed the screen's rate from the gaps between pictures: a real 60 Hz screen's gaps wander
from about 15.4 to 17.9 ms, past its 3% margin, so it tipped into the clock, never came back,
and there the game took 40% longer (Paul's 60 Hz screens: 40.4 s against 28.6 for one walk).
`pace.c` now asks SDL for the screen's rate once a second (`pace_ask_screen`, `sdlsubs.c`, so a
window dragged to another screen follows), and keeps the turns by the clock only when it is
more than 1 Hz from 60; at 60, 59.94 or an unknown rate, vsync keeps time as before. On the
clock, a faster screen waits out each turn's time, and a slower one leaves out a picture now
and then, never two in a row. `Delay` (`amigaos.c`) calls `sdl_pace_hold` after the game's own
waits, so the clock picks up where the wait ended and those turns come 20 a second, as at 60 Hz
(the branch's version gave 16.7 or 18.8). The walk took 28.2 and 29.4 s against HEAD's 28.9
and 31.5 on the M2's screen. `tests/pace.c` runs it at 30 to 144 Hz with no SDL; no screen
here is other than 60 Hz, so the clock hasn't been seen on one. The Apple TV branch still has
the guessing version.

**26. Two of the appletv branch's fixes, brought back. Done** on 15 November 2026. Some of
that branch's 19 commits help the Mac as much as the TV, and every merge of `paintmap.c` risked
a conflict while they stayed apart.
- **The painted map and the 2xBR filter on every core** (`a9e36e7`): `par_rows` (`par.c`) runs
  their rows in bands with Grand Central Dispatch, and plain ground skips `paint_ground`'s 3 x 3
  weights. On the Mac release build, by that commit's measure, the painted map went from 19.5
  to 2.1 ms a picture and 2xBR from 4.4 to 1.0. Script 29 found the shortcut wasn't the same
  pixels, as the commit said: it read a kind's own texture, `tex[k]`, which a kind drawn with
  another's (`a>b`: shadow on the grass, the mountains' turned faces, the countertop) never
  fills, so wide stretches of them were painted black (the tree shadows in Marheim, on the
  Apple TV since 13 November). It reads `tex[base[k]]` now, as `paint_ground` does, and all
  eight sums are unchanged.
- **The inventory after an art switch** (from `388f0f2`): switched with F10 or F12 while the
  inventory showed, the page went blank, since the painted art records the items instead of
  drawing them into the page. `show_inventory` (`fmain.c`) draws it again when the art has
  changed. Script 30 (`tests/e2e/artswitch.txt`, without the branch's Settings-screen steps)
  fails on its inventory picture without the fix.
Left on the branch, as Paul's to choose for the Mac: the game pad's command panel and magic
wheel. (`pace.c` came over as item 27.)

**25. The painted map, pinned. Done** on 15 November 2026. The painted pictures weren't
compared because the paintings changed daily, but the map's painting has settled, and
`paintmap.c` is where much of the new code is: its grain kinds and row rules were checked only
by eye. A new test driver step, `ground FILE`, writes a checksum of the play area as the
painted map composes it (`sdl_smoothed`, `sdlsubs.c`): the painted ground and tiles over the
smoothed 1987 pixels, before the painted figures go over them, so repainting the figures
leaves it alone. Script 29 (`tests/e2e/ground.txt`, four parts) takes it in eight places:
Tambry, Marheim's streets and houses, the brown and the grey mountains, a small keep, a room
with a torch and a banner, the inn's tavern and a cave. Each place has only Julian, since a
1987 figure with no painting is drawn into the map. The sums repeat exactly, and match with
either art. Checked: a scratch build with the grain's hue shift changed a little (2.5 to 2.6)
fails five of the eight; one that draws no painted figures at all passes. After a meant change
to the map, `tests/e2e.sh --record ground`, having looked at the places.

**24. The kinds list's two copies. Done** on 15 November 2026. `paintmap.sh` copies
`utility/sprites/mapkinds.txt` over `assets/hires/map/kinds.txt`, the copy the game reads, but an
edit could go into either. On 14 November the indoor walls' approved rules were only in the
game's copy; the next `paintmap.sh` run would have put the old walls back with nothing failing.
`tests/check.sh` (`--quick` too) now stops when the two differ and shows the lines, and both
files' headers say which to edit. In the same round, the step that whitens a painting's cast
shadow before it is fitted (the cabinet's), which had been a scratch tool, is in the repo as
`utility/sprites/deshadow.swift`; it reproduces `raw/wardrobe-fit-11.png` exactly.

**23. The next four long modern functions. Done** on 14 November 2026. After item 15 these
were the longest code the port added. `testdrive_frame` (153 lines) runs each step through
`run_step`, with `pad_event`, `heap_check`, `set_hero`, `jump`, `need_play` and `write_or_stop`;
`hires_page_load` (127) calls `load_base`, `follow_palette`, `follow_sky`, `load_words`, `is_sky`
and `copy_low` (the last two each replace code written out two or three times);
`draw_following` (119) calls `colour_changes`, `smoothed_changes` and `recolour`; and
`sdl_drawframe` (118) draws each viewport with `draw_viewport`. The longest modern function is
now 85 lines (`parse_step`). Seen alone, two of the new pieces drew analyser findings the whole
functions hadn't: `follow_sky` now returns at once for a picture at a negative place (never
the case), and `smoothed_changes` zeroes its buffer (`calloc`), which it then fills entirely. The
`draw_shadow` false positive went too (`make analyze`: 7 findings). `make format-check`'s hint
is now `git clang-format --force HEAD`: without `--force` it won't touch a file with changes not
yet staged. Checked: all 75 painted screenshots of the 29 scripts byte-identical, every golden
state matched, `make check` passes.

**21. Stricter warnings for the modern files. Done** on 14 November 2026. The makefile's
`MODERN` list (the port's own files) now includes `paintmap` and `pad`, which it had missed, and
adds `-Wshadow -Wcast-align` to them. The makefile had left both off because they only flagged
1987 globals and SDL's pixel casts; with those fixed they guard against a local hiding `v`, `rp`
or `wt` by mistake. Renaming: 24 parameters and loop counters. Casts: 6 rows of 32-bit surfaces,
now through `pixel_row` (`hires.h`). Deleted: `save_png_1bpp_asset`, `save_png_5bpp_asset` and
`save_raw_asset` (about 110 lines), which nothing called. `hdrive.c`'s disk-I/O stubs and
`AllocRaster` also have no callers but stay, as they stand for the 1987 calls. Checked: the
disassembly of every object (`otool -tV`), function by function, is unchanged except for the
three functions that now call `pixel_row` and the three deleted ones; all 75 painted screenshots
of the 29 scripts are byte-identical; `make check` passes.

**14. The painted frames' table. Done** on 14 November 2026. `hires.c`'s `sets[]` was 317
entries written out by hand (about 440 lines), and every painted sheet added one, so sessions
painting at once edited the same lines. It is now read from the painted strips' file names the
first time a sheet is attached: `assets/hires/<sheet>_frames_<a>-<b>.png` (or `_frames_<a>.png`)
holds frames a to b of the sheet `assets/<sheet>_<w>x<h>_x<n>.png`, so a new painting needs only
its file. A name that doesn't fit, or whose sheet isn't there, is logged and left out, and
`tests/frames.c` now fails for any strip in `assets/hires` the table doesn't hold. Pinned twice:
the table read from the names was compared once with the old one, entry for entry (all 317 the
same), and all 75 painted screenshots of the 29 scripts (`E2E_SHOTS`, item 15) were
byte-identical before and after.

**15. The long modern functions. Done** on 13 November 2026 (`sdl_pump` on 12 November, under
the pad script's "The split and the pad"). `paintmap_compose` (145 lines) is now 61, calling `map_page`,
`classify_page`, `smooth_kinds`, `kind_tints` and `paint_tile`; `hires_draw` hands each painted
strip to `draw_painted`. Nothing they draw changed, and a test pins that: `E2E_SHOTS=dir
tests/e2e.sh` takes a screenshot of the window at every picture step of every script and keeps
them, so two runs can be compared file by file (`diff -rq`). With `E2E_ART=painted`, all 75
screenshots of the 29 scripts were byte-identical before and after the split. Making them
repeatable needed one fix: the witch's beam flickered between its two paintings by the wall
clock (`SDL_GetTicks`), so a screenshot of it depended on the machine's speed; it now changes
every 7 frames (`BEAM_FLICK`, about the same 120 ms), so what the window shows follows the play
alone.

**12. `sdl_pump`. Fixed** on 11 November 2026. It now takes every event waiting (`while`, not
`if`, round `SDL_PollEvent`), as the Amiga's input handler did on each interrupt, so a pad's
stream of axis events or a burst of keys can't fall behind. Keys and menu clicks still reach the
game through the key buffer in the order they came; the mouse's position and held buttons end
up as they are at the end of the call. One thing changes: a press and release outside the menu
inside one frame (about 17 ms) now leaves the button up when the game looks, where before the
game saw the press first. Real clicks last far longer. `tests/input.c` (`make test`) queues
five key presses and releases and a menu click, calls `sdl_pump` once and checks all 12 codes
reach the key buffer in order; with the old `if` it got 1. The game also reached its main loop
headless and quit on SIGTERM (SDL's quit event) with code 0. `make test` now builds and runs
every test in its `TESTS` list.

**10. Unchecked reads and allocations. Fixed** on 11 November 2026. `read_score` already
checked its reads (`CHECK`, which reports and quits). `OpenFont` now checks each of its reads
and both `calloc`s, and on any failure (a short file, no glyphs, no memory, a PNG that won't
load) frees what it had, logs why and returns NULL. `open_all` then stops with code 40 and
says on stderr which files it couldn't load, where the game used to start with a font of zeros
or crash on a null one. It also checks the colour maps (41) and the page buffers, `bmask_mem`,
both `backsave`s and both `shape_queue`s (42), as it already did its other allocations.
`make_yuv` sets its capacity only once the `malloc` has worked, and when it fails `xbr2x`
doubles the frame plainly instead of writing through a null buffer, trying again next frame. A
failed start now exits with 1 (`close_all` used to exit 0 whatever happened). Tested by
starting the game in a scratch folder linked to the real files but with `topaz_8.fnt` cut one
byte short, cut to its 3-byte header, empty, and with `topaz_8.png` missing: each stopped with
"can't load its fonts", "Init error=40" and exit 1, with the reason in the log; the undamaged
copy ran. The allocation failures weren't forced: each path was read through instead.

**What not to do.** Don't silence the 400-odd conversion warnings in the original code, rename
its globals, split `main` or `do_option`, or reformat it beyond `.clang-format`. Each of those
risks play for no gain.

## 3. Unit tests

### Framework

A plain C runner with a small header of its own (`tests/t.h`: `EXPECT`, `EXPECT_EQ`,
`EXPECT_MEM`, a list of test functions, a count of failures, exit code non-zero on failure).
That's about 50 lines and needs nothing installed. If something ready-made is preferred,
`greatest.h` or `utest.h` (single headers, permissive licences) would do; vendor the header into
`tests/`. Avoid the names `CHECK` and `ASSERT`, which `amigaos.h` already defines.

Layout and build:

- `tests/` for test sources, so the game's `$(wildcard *.c)` never picks them up.
- `make test` builds into `build/test/` with `-fsanitize=address,undefined` and runs each test
  binary from the repo root, read-only. Anything a test writes goes to a `mktemp -d` directory.
- To link game code into a test, compile `fmain.c` for tests with `-Dmain=fta_main`, so a test
  can have its own `main` and still use everything else unchanged.
- Each test that touches game globals runs in its own process (a separate binary, or the runner
  forks per test). There's no way to reset the original's globals cleanly.
- Leave `logfilep` NULL (the log then goes to stdout) or point it at a temporary file; at the
  default log level the per-call traces aren't written at all. Call `SDL_Init` with the dummy video and audio drivers where
  SDL is needed. That's simpler than stubbing SDL.

**As built** (11 November 2026): each test is its own program, `tests/<name>.c`, linked against
the game's objects in one piece with the game's `main` hidden (`ld -r -unexported_symbol _main`),
so no `-Dmain` is needed and every test starts with fresh globals. `tests/t.h` (`EXPECT`,
`EXPECT_EQ`, `t_done`) is the shared header; there is no list of test functions, as each
program is short. `make test` builds into `build/debug/test/` without sanitisers, and
`make CONFIG=asan test` builds into `build/asan/test/` with them (and the `libSDL3.dylib`
symlink, without which the first test hangs on sdl2-compat's dialog). Both pass.

### Testable now, with no code changes

These are pure, or nearly so. **Done** (11 November 2026), all but 8: 1 in `tests/scaler.c`,
2 in `tests/endian.c` (with `read_be32` at every alignment), 3 and 4 in `tests/keys.c`, 5 in
`tests/cstring.c`, 6 in `tests/random.c`, 7's `wrap` over all 65,536 values in
`tests/movement.c`, and 9 in `tests/structs.c` (with field offsets and `-fsigned-char`; the
asserts are in the test, not `ftale.h`, and `struct missile` is left out, as it lives in
`fmain.c` and isn't saved). Each was checked to fail: in a scratch copy, a one-line bug in the
code under test (a byte mask in `swap_endian16`, the full-buffer check, `c_string`'s limit,
`rnd`'s modulus, `vel_x` widened, `wrap`'s bit, and the scaler's blend, distance and neighbour
table) made its test fail. A constant added to the scaler's brightness wasn't caught, rightly:
it changes no colour difference, so no output.

1. **`xbr2x`** (`xbr.c`): a flat image stays flat; the output is 2w × 2h; a one-pixel diagonal
   line gives blended corners; a checksum of a fixed 16 × 16 test image, pinned.
2. **`swap_endian`, `swap_endian16`** (`sdlsubs.c:43`), with `big_endian` set both ways.
3. **The key ring buffer**: `add_to_keybuf` and `get_from_keybuf` (`sdlsubs.c:480`): first in,
   first out; wraps at 128; a full buffer drops the new key and keeps the rest.
4. **Menu clicks**: `ft_mouse_pos` and `ft_mouse_button` (`sdlsubs.c:506`, `:548`): a click in
   each of the 12 panel slots queues `'a' + slot`, and the release queues it again with the 0x80
   up bit.
5. **`c_string`**: a 300-character string of control characters, under ASan. Item 3 is fixed
   and passed this by hand in a scratch harness; this makes it a test.
6. **Random numbers**: the first 20 values of `ft_rand`, `bitrand`, `rnd`, pinned as they are
   now (a characterisation test, not a statement that they're right), with a call to the C
   library's `rand()` before each, which mustn't move them.
7. **Movement arithmetic**: `newx`, `newy`, `wrap` (`fsubs.c:1703–1800`) over every direction
   0–9, speeds 0–8 and x at 0, 1, 0x3fff, 0x7ffe, 0x7fff, y with the top bit set and clear. The
   expected values come from a few lines in the test that model the assembler's word arithmetic
   (`muls.w`, `lsr.w #1`, `add.w`, `and.l #$7fff`), so the test checks the translation, not
   itself. Done for `newx` and `newy`, with the negative directions, in `tests/movement.c`
   (item 7), and for `wrap`.
8. **Number printing**: `prdec` (`fsubs.c:503`), by capturing what reaches `Text()`.
   **Done** (12 November 2026), in `tests/text.c` with item 10: ten values at every width from
   1 to 9. It pins two quirks: a number wider than its space shows its leftmost digits
   (2147483647 in 9 is `214748364`), and a negative one in too narrow a space loses its sign.
9. **Struct sizes**: `_Static_assert(sizeof(struct shape) == 22)` and the same for `object`,
   `extent`, `missile`. These could go in `ftale.h` itself; they change nothing.

### Testable with small seams

10. **Text wrapping and narration**: `extract` (`fmain2.c:647`) through `msg`, `event` and
    `speak`, for every entry in `event_msg` and `speeches` and each of the three brothers.
    Capture each line `print` receives into a golden text file. Run under ASan, which also
    checks `mesbuf[200]` never overflows. The seam is `print`/`Text`: the test provides its own
    `Text()` that records the string. That means linking without `amigaos.o`'s `Text`, or giving
    the shim a hook pointer.
    **Done** (12 November 2026), in `tests/text.c`, with a hook pointer: `Text` (`amigaos.c`)
    hands each string it draws to `text_seen` when a test sets it, and `narr.c` exports its
    four tables' sizes so the test can walk them. Every message in `event_msg`, `speeches`,
    `place_msg` and `inside_msg` (39, 61, 27 and 23) goes through `msg` as in play, and the
    three `extract` calls with `fmain.c`'s own strings; one with a `%` once for each brother.
    Their lines go in `tests/golden/text.txt` (shared golden handling now in `tests/golden.h`,
    the collision test's too), and each message checks no character was lost. Under ASan the
    longest message uses about 145 of `mesbuf`'s 200 characters (`mbuf` isn't reset between
    lines, so it is the whole message that must fit). It fails on each of six deliberate
    changes: the line width, the wrap count, the brother's name, `prdec`'s width, the line's
    position and one message reworded.
    It found a bug from 1987: after a forced line break (character 13), the next line's first
    character is lost, in six speeches (15, 38, 45, 46, 48 and 50): "nstantly Julian felt much
    better.", and five lose an opening quotation mark. `extract` ends the line at the break,
    which it never stored, then starts the next line a character further on. **Fixed** at
    Paul's word (12 November 2026): the break now takes its place in `mesbuf` as a space does
    (`lbreak = mbuf++;`). The six speeches' lines, for each brother, are the only answers that
    changed, and the test now expects no character lost.
11. **Map and collision lookups**: `px_to_im`, `mapxy` (`fsubs.c:867`, `:1531`), `prox`
    (`:2206`), `proxcheck` and `calc_dist` (`fmain2.c:298`, `:351`). Load region 3's data
    (`load_new_region`, from `assets/*.bin`), then record the terrain at a grid of points and the
    results of `prox` near known walls. Pin them as golden values. This is the most valuable
    characterisation test for the original code, because collision is where a change in
    arithmetic would show in play.
    **Done** (11 November 2026), in `tests/collision.c`, with no seam needed. It starts the game
    headless the same way as test 14 (the start and clean-up are now shared, in
    `tests/headless.h`), loads every region (0–9, and 4 again with the statues, which opens
    Azal) and places it as `gen_mini` does. Per region it records the tile at every map square
    (`mapxy`), the terrain at every 8×8 block (`px_to_im`, whose answer is the same across one),
    `prox` at two points in each block so its two feet fall both in one block and in two, and
    rows past the region's edges (the row clamp, the column wrap). Each region becomes one line
    of counts and hashes in `tests/golden/collision.txt`. `proxcheck` is checked by hand round
    Tambry (another figure blocks within 10 across and 8 down; figure 1, the dead and carriers
    never do; only the first `anix` count) and swept over the ground there and indoors round
    types 8 and 9: an enemy is blocked where `prox` says, the hero passes 8 and 9, a wraith
    passes all. `calc_dist` has eleven worked cases and a hashed sweep. 640,864 checks, under
    3 s, clean under ASan. It fails on each of seven deliberate changes: a `tbit` shift,
    `prox`'s left threshold, `px_to_im`'s row clamp, `proxcheck`'s width, the hero passing 9,
    `calc_dist`'s 5/7, and the statue count. After a change that is meant (new map data, say),
    `FTA_RECORD=1 build/debug/test/collision` rewrites the golden file; say why in the commit.
12. **The kinds list**: `paintmap.c`'s parser of `assets/hires/map/kinds.txt`. The path is
    hard-coded inside `load()` (`paintmap.c:140`); split it into `load_kinds(FILE *)` so a test
    can feed it a fixture with `a>b` bases, tile masks and the 48-kind limit.
    **Done** (12 November 2026), in `tests/kinds.c`. `load()` now opens the file and passes it to
    `paintmap_load_kinds(FILE *)`, which starts afresh each time; `kind_of`'s rule search is
    `rule_kind`, which `paintmap_rule_kind` gives the tests without the texture check. Lists
    read from memory check that the most particular rule wins whatever the order of the lines
    (set and tiles, then set, then every set), tile ranges, tiles past 63 left out, `a>b` and its
    base, `keep`, comments and short lines; past 48 kinds and 256 lines the rest are left out
    and said once. Then the real `kinds.txt` is read whole, under both limits. It fails when the
    last matching rule wins instead of the most particular.
13. **Painted-frame lookup**: `hires_frame` and `hires_record` (`hires.c:368`, `:389`): a frame
    inside and outside each set's range; a record wider than `MAX_W` or past `MAX_DRAWS` is
    refused. This needs a fake `SDL_Surface *` as the sheet key, which is easy.
    **Done** (12 November 2026), in `tests/frames.c`, with one seam: `hires_set_info` reads
    `sets[]` one entry at a time. Every entry is attached to a stand-in sheet and checked: its
    frames lie within its sheet (the frame count is in the sheet's file name), no frame is
    claimed by two entries, its strip loads and holds that many frames of the sheet's shape at
    one zoom, and `hires_frame` finds each frame at its row and none just outside. Then nothing
    is found with painted frames off, for no sheet or an unknown one; and a record larger than
    `MAX_W` x `MAX_H`, or the 97th on a page, isn't kept (`hires_overlaps` doesn't see it).
    `tests/limits.c` already checks that each is logged once. It fails when an entry's count is
    one too many, which a painted sheet added by hand could easily do.
14. **The save format**: set the saved globals to a pattern, save, zero them, load, compare; a
    truncated file, a file without the tag, and an `anix` of 200 are all rejected or clamped.
    (Done once by hand in a scratch build when item 1 was fixed; this makes it a test.)
    **Done** (11 November 2026), in `tests/save.c`: it starts the game headless (`sdl_init`,
    `open_all`) in a scratch folder with `assets/` and `game/` linked in, which it removes at the
    end, so no save lands in the repo. Every variable `save_misc` saves is filled through its own
    table (`saved_misc_var`, `fmain.c`, the one seam added), and the table is checked against
    the 1987 block's 43 names in order, since a variable left out of it would otherwise go
    unseen. The pattern covers the actors, the three inventories, the missiles, the extents and
    every object list; `actor_file`, `set_file` and `brother` keep valid values, as the code
    after a load reads their sheets, and `encounter_type` stays 0, as a load clears it. The
    round trip compares two state dumps (`dump_state`) line by line. The damaged files: one
    without the tag must load nothing (the dump is unchanged), one cut in half must report an
    error, and one with `anix` 200, `anix2` -3 and `mdex` 9 must come back as 20, 20 and 0.
    422 checks, passing with and without ASan. Checked to fail: a variable dropped from the
    table, the tag check removed, the `anix` clamp removed, a variable skipped on load (the last
    two crash), and the zero-length fix below reverted.

    It found two things. **Fixed:** `saveload` took a 0-byte item as a failed write or read
    (`fwrite` and `fread` count whole items, so they return 0), which made a save with an empty
    object list report "Couldn't save game"; AmigaDOS's `Write` and `Read` returned the 0 bytes
    moved, which the 1987 code (`if (err < 0)`) took as success, so a 0-byte item is now
    skipped. No region's list is empty at the start of a game, so it's unlikely to have shown in
    play. **Also fixed** (11 November 2026): a load trusted `brother`, `actor_file` and
    `set_file`, which choose the sheets `shape_read` reads straight after it, so `brother` 0
    read sheet -1 and crashed (found when the test first ran, before it set `brother`); and a
    file cut short loaded up to the cut, then reported the error, leaving the game half loaded.
    A load is now all or nothing: `savegame` first saves the game as it is into memory
    (`open_memstream`) through the same code a save uses (`save_body`, the old inline body,
    moved out unchanged), loads the file, and if the file was short or its brother (1-3), sheet
    numbers (within `cfiles`) or region (below `NO_REGION`) are out of range, reads the copy
    back (`fmemopen`), so the game is exactly as it was, says "Couldn't load game" and skips
    the work after a load. Only a damaged or edited save can do this. The test now checks a
    file cut short and files with `brother` 0 and 4, `actor_file` 99, `set_file` -1 and
    `region_num` 50 all leave the state dump unchanged (1637 checks); against the old code it
    crashes. The numbers are checked as soon as they're read, and a failed load skips
    `mod1save`, so nothing indexes with them first (ASan caught `blist[-1]` there before that).
    All passes with and without ASan, with the E2E scripts and the analyser (nothing new). The
    count clamps stay, for a file long enough to read what they allow.

15. **The Settings window** (added 15 November 2026, item 30): `tests/settings.m`, the first
    test in Objective-C (the makefile builds a test from `tests/<name>.m` with `-fobjc-arc`
    when there is no `.c`). It makes the window as `settings_init` does, offscreen and never
    shown, and checks the Keys tab against `KEYS.md`, which it reads itself: a heading for each
    table, a row for each key row, two columns, no cell empty or with Markdown left in, no
    heading last or followed by another, a few rows by name (the backquote, which `KEYS.md`
    escapes, among them), every cell wrapping, and the K row (a key for a door) taller than
    the I row. Then Cmd+W closes the window and other keys go on to it; and `settings_init`
    puts "Settings…" with Cmd+comma after About in the application menu. 109 checks.
    `settings_show` isn't run, as it would put the window on the screen.

## 4. End-to-end tests

### What already works

I checked this. The game runs headless with `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy`,
plays the opening, and reaches play in Tambry with no input. Sent SIGTERM, it gets
`SDL_QUIT`, saves `logs/fta-screenshot-quit.png` (a full 1280 × 800 painted frame) and exits 0.
Two runs side by side wrote the same log apart from pointer values and where each was stopped,
so the game is already close to deterministic. Three things make that so: `rand()` is never
seeded, `AllocMem` zeroes everything it allocates (`amigaos.c:11`), and the game's time of day
is its own counter, not the clock.

One catch on this Mac: with ASan, sdl2-compat can't find SDL3 and shows a modal "Failed loading
SDL3 library" dialog, which hangs a headless run. A symlink to `/opt/homebrew/lib/libSDL3.0.dylib`
named `libSDL3.dylib` beside the test binary fixes it (sdl2-compat looks in `@executable_path`).

### What it needs: a small test driver in the modern layer

No change to the original code. Add `testdrive.c` and two hooks:

- **A script**, named by `FTA_SCRIPT=path` (an environment variable, so `main`'s argument
  parsing needn't change). One step per line, keyed to `frame_counter`:

  ```
  # frame  action
  10   key 0x20 down        # Space: skip the opening
  11   key 0x20 up
  300  key 24 down          # keypad 4, walk west
  360  key 24 up
  400  key '0' down         # fight
  430  key '0' up
  450  slot 2               # click menu slot 2 ('c'), down then up
  500  dump walk.txt        # state dump
  501  shot walk            # screenshot
  600  art original         # hires_enabled, paintmap_enabled, sdl_smooth off
  900  quit
  ```

  Keys go in through `add_to_keybuf`, exactly as `sdl_pump` does it, and menu slots as
  `'a' + slot` and then `| 0x80`. The hook goes at the top of `sdl_endframe`
  (`sdlsubs.c:267`), which every frame passes through.
- **Fast time**: with `FTA_FAST=1`, `Delay` (`amigaos.c:32`) skips its `SDL_Delay(20)` but still
  calls `sdl_endframe` once. The opening has several one- and two-second delays (only 156 frames
  were drawn in 30 seconds of a plain run, mostly waiting), and with no real events arriving,
  sleeping adds nothing. Don't reuse `cheat2` (`-f`) for this; it also speeds up time in play.
- **A watchdog**: a maximum frame count after which the run fails with a non-zero exit, so a
  game stuck in a menu doesn't hang the test.
- **State dumps**: a text file with one `name value` line per field of the save state (item 1's
  struct gives the list): position, region, stats, brother, day and night, inventories, actors,
  plus `frame_counter`. Text diffs well and doesn't depend on art.
- **Run directory**: every run in a fresh `mktemp -d` with symlinks to `assets/` and `game/`
  and an empty `logs/`, as I did. Saves and the log go there and never touch the repo. (Even
  better, once there's a save directory setting, as the tvOS plan needs anyway.)

**As built** (11 November 2026), as above with these details:

- `testdrive.c` and `testdrive.h`; the hooks are one call at the top of `sdl_endframe` and one
  test in `Delay`. With none of the settings in the environment, nothing changes.
- Steps: `key K down|up`, `ctrl down|up`, `tap K` (released on the next frame), `slot N`,
  `pad B down|up` and `axis A V` (a game pad's button or axis, pushed as an SDL event so it goes
  through `sdl_pump` and `pad.c`; SDL's names, such as `start`, `leftshoulder`, `leftx`),
  `dump FILE`, `shot` (the ` key's screenshot, into the run's `logs/`), `picture FILE` (below,
  "What to compare"), `art original|painted`, `heap mark` and `heap check KB` (`make
  leaks-quick`, section 5), `give ITEM N` and `gold N` (added 12 November 2026: the hero is
  given an item, by its number in `inv_list` or its name with `_` for spaces, or gold, so a
  script reaches play that needs a key or a magic item without the walk to find one; a `give`
  in the opening, before a brother has set out, stops the run with 4), `jump DX DY` (added
  the same day: the hero and the map moved by any amount, as the 1987 Ctrl+arrow cheat moves
  them 280 or 150 at a time, to stand him by a person exactly; also only once play has
  started), `luck N` (added 13 November 2026: the hero's luck set to 0–99, so a script can
  bring on a brother's last death without the four deaths from 20), `hunger N`, `fatigue N`
  and `vitality N` (added the same day: each set to 0–999, so a script can reach a long day's
  hunger and sleep without playing it), `quit`. Keys are the game's codes, a quoted character, or names
  such as `space` and `kp1`–`kp9`. A bad script stops the run with exit code 4; the watchdog
  (`FTA_MAX_FRAMES`) with 3; a failed `heap check` with 5.
- The dump (`dump_state`, `fmain2.c`, with `dump_misc` in `fmain.c` reading the same named
  table `save_misc` writes) holds everything a save holds: the 43 saved variables, the actors,
  the three brothers' inventories, the missiles, the extents and every object list.
- `tests/e2e.sh` (`make e2e`) runs each `tests/e2e/<name>.txt` in a fresh `mktemp -d` folder with
  the 1987 art, and compares every dump with `tests/e2e/golden/<name>/` exactly; `--record`
  keeps a run's dumps as the new golden state. `E2E_BIN=build/asan/fta` runs it sanitised,
  `E2E_ART=painted` with the painted art. On a failure the folder is kept, with a `.diff` for
  each dump that differs.
- All seven first scripts are in, script 1 also run with `-ending` (`ending`), the dungeon
  added as 8 and the game pad as 9: `start`, `ending`, `walk`, `fight`, `menus`, `save`,
  `regions`, `witch`, `dungeon` and `pad`. With `FTA_FAST` and the 1987 art a thousand frames take about 18
  seconds, and all ten scripts about two and a half minutes; with the painted art each takes several times
  as long. Two runs side by side gave identical dumps; the painted art gives the same dumps as
  the 1987 art; ASan and UBSan report nothing.
- **Game arguments**: a comment line `# args A...` in a script gives the game those arguments
  (`tests/e2e/ending.txt` has `# args -ending`). A run that ends by itself, before any quit
  step, passes if it exits with 0; without the line, the same script stops at the watchdog
  (exit code 3) and fails, which was checked.
- **Found at once under ASan**, and fixed: the menu-key loop (`fmain.c`) searched `LMENUS`
  (38) entries of a 37-entry `letter_list`, as in 1987, reading past its end whenever a key
  matched none; and `map_adjust` (`fsubs.c`) shifted a negative number left. The second was
  also a translation slip: the assembler's `lsl.w`/`asr.w` sign-extends from bit 14, and the
  port's `(x << 1) >> 1` on an `int` did nothing. It now does as the assembler does, which
  changed one dumped value during the opening (`map_x`, before Julian is placed and the map is
  shown) and nothing in play so far; the start script's golden state was recorded again.

### What to compare

- **State dumps against golden dumps**: the main check, and stable as the art changes.
- **Original-art pictures, exactly**: with `art original` the picture is the game's own
  pixels, so compare exactly. Better than the 1280 × 800 window capture (1.4 MB a picture) is a
  dump of the page bitmaps and palettes, which is small and independent of SDL's scaling.
  **Done** (12 November 2026): the driver's `picture FILE.png` step (`write_picture`,
  `testdrive.c`) lays out what the viewports show, each viewport's visible part of its bitmap
  at its place, as a 640 × 400 paletted PNG (Amiga lines doubled, low-resolution pixels
  doubled across; the play area's 32 colours are entries 0–31, the text area's 32–63), about
  10 KB. It never goes through SDL's renderer, the 2xBR smoothing or the painted overlays. Beside
  it, `FILE.png.sum` holds the size and a 64-bit FNV-1a checksum of the colours and pixels;
  `tests/e2e.sh` compares that, not the PNG's bytes, which depend on the encoder (SDL_image on
  tvOS may not be the Mac's). The golden PNG is kept to look at. Every script has pictures, 23
  in all: the opening and Tambry, walking, the menus, saved and loaded, the fight, each outdoor
  region, the witch's beam, the troll cave and the ending's three screens.
  Pictures are compared only with the 1987 art: with the painted art on, painted figures are
  drawn over the bitmaps instead of into them, so the bitmaps differ (the opening's are the
  same). Repeat runs give identical sums, and the debug, ASan and release builds agree.
  **Checked it catches what the dumps can't:** a scratch build whose paletted-PNG loader
  (`load_indexed_png`) read colour 1 as colour 2 passed every state dump, and failed two
  scripts on their pictures (a region and the witch's). That is the shape of APPLE-TV.md's
  first risk, SDL_image on tvOS handing back the wrong pixels.
- **Painted-art screenshots, loosely** (as planned, and as it is): the painted sprites and ground change daily, so a golden
  picture would need regenerating every day. (The painted map alone is now pinned, since it has
  settled: script 29, item 25.) Check that the run completes with no sanitiser
  report, and keep pictures as artefacts to look at, not to compare. Run every script in both
  modes anyway, because the painted path (`hires.c`, `paintmap.c`) is where most new code is.
- **Logs**: pointer values, the timestamp line and frame numbers masked, then compared. Useful
  as a coarse "did anything change" signal while refactoring a modern layer.

### First scripts

1. **Start and quit**: the opening with no input, then quit at a fixed frame. Run in both art
   modes and with `-ending`.
   **Done**: `tests/e2e/start.txt` (11 November 2026), and with `-ending`
   `tests/e2e/ending.txt` (12 November 2026), which dumps the state as the placard shows, takes
   screenshots of the placard, the homecoming picture and the closing words, and passes when the
   game ends by itself with exit code 0.
2. **Skip the opening and walk**: Space, then each of the eight directions for 60 frames;
   dump the position after each.
3. **Fight**: walk to the first enemy that appears near Tambry with the fixed seed (find the
   frame once, by hand) and hold fight; dump vitality and the enemy's state.
   **Done** (12 November 2026): `tests/e2e/fight.txt`. Julian jumps four times east of Tambry
   with the debug cheats (below, script 6) and waits; the first enemy, a type 2, race 1 figure
   with vitality 12, reaches him by frame 850. He holds fight (the `'0'` key) from then, strikes
   it twice (12, 9, 6) and it runs. Dumps as it comes, after the blows and once it has gone.
   **Rewritten** (12 November 2026) when `set_course` was translated: four enemies now steer
   towards him and arrive around frame 525, so he holds fight from frame 470; they hit him down
   to vitality 6 by frame 550 and kill him by 575, as he kills one of them (dead by 600). Dumps
   as they come, as he's hit (with a picture) and once both have fallen.
4. **Every menu**: each category and sub-menu through slot clicks and letter keys (`I`, `T`,
   `?`, `U`, `G`, `Y`, `S`, `A`, `O`, `R`, `W`, `B`, `E`, F1–F7, `K`), checking it doesn't crash.
   Use `M` and `F` to toggle music and sound, and Space to pause and resume.
5. **Save and load round trip**: play to a point, change something visible (pick up an item,
   walk), save to slot A (Game, Quit, Save, A), dump, quit. Then in a new process with the same
   run directory: Load A, dump. The two dumps must agree on every saved field. (Item 1 is now
   fixed: a scratch build showed the stats lost before and kept after; this script makes that
   a test.)
   **Done** (11 November 2026): `tests/e2e/save.txt` walks Julian east, saves to slot A (`Q`,
   `V`, slot 0) and dumps the state on the next frame; its second part, `save.2.txt`, is a new
   run of the game in the same folder that loads slot A (`L`, slot 0) and dumps. `tests/e2e.sh`
   now runs a script's later parts (`<name>.2.txt` and on) in the first part's folder, and a
   comment `# same A B except V...` checks two dumps agree line by line apart from the variables
   named. Here that is `daynight` alone, one tick on after the load: the game can't be paused
   for the save, as the menu keys are ignored while paused. Both dumps are also kept as golden
   state. A load that left out `daynight` failed it; one that left out `hero_x` didn't, rightly,
   as the game sets `hero_x` from the hero's figure every frame.
6. **Other regions**: the original's Ctrl+arrow jumps (`fmain.c:1699–1717`) move across region
   borders, which exercises `load_new_region` and the painted-map loader under the sanitisers.
   **Done** (12 November 2026): `tests/e2e/regions.txt`. The driver has a `ctrl down` / `ctrl
   up` step (`testdrive.c`), which sets `cheat1` as `sdl_pump` does from a key's modifiers; with
   it held, the arrow keys jump the hero 280 map pixels east or west and 150 north or south.
   From Tambry (region 3) Julian jumps through regions 2, 4, 5, 7, 6 and 0 to 1, with a dump and
   a screenshot in each. Jumps that go past y = 32768 wrap and can drop him in the sea; this
   route doesn't.
7. **The witch**: once there's a way to reach her (a saved state next to her), a run that shows
   the witch, to keep item 2 fixed.
   **Done** (12 November 2026), without a saved state: `tests/e2e/witch.txt`. She is indoors
   (region 8), so the jumps can't reach her: 27 east and 57 north bring Julian near her castle's
   door (outside at 26624, 7008); he walks east and then north through it ("He entered the
   castle."), and one more jump north puts him beside her. Her beam drains him from vitality 19
   to 0 in about 150 frames; dumps inside the door, beside her, as he weakens and as he falls,
   and a screenshot shows the beam drawn.
8. **Dungeons** (added 12 November 2026): `tests/e2e/dungeon.txt`. Script 6 keeps to the
   eight outdoor regions and script 7 reaches region 8 (inside buildings); this one reaches the
   dungeons, region 9. Julian jumps to the troll cave north-east of Tambry (13 east, 26 north),
   walks south-east into its mouth, walks east inside, then west out through the same door to
   region 3, with dumps inside, further in and outside again.
9. **Game pad** (added 12 November 2026): `tests/e2e/pad.txt`, the game played with a pad's
   events, which unlike the other scripts' keys go through `sdl_pump` and `pad.c`. Menu skips
   the opening; the left stick walks north, north-east and east on the walk script's frames,
   and those four dumps equal script 2's exactly (checked once, by hand); A, then R2, hold
   fight (the fight states show); X takes ("Take What?"); View shows the inventory (a
   picture); B looks; Menu pauses (the day clock stops) and resumes.

   **The split and the pad** (12 November 2026). `sdl_pump` is now a loop over small
   functions: key down and up, the port's own keys, mouse buttons, pads added and removed, one
   key lookup in place of two copies of the search. `tests/input.c` was widened first (arrows,
   keypad, repeat, keys with no code, Ctrl and Alt, the right button, quitting) and gave the
   same results before and after. `pad.c` turns a pad into the keyboard's codes, as APPLE-TV.md
   section 4 proposes: the left stick walks (eight 45° sectors and a dead zone, settled once per
   `sdl_pump`: a move's two axes are two events, and settling after each gave a wrong direction
   for a moment, which the test caught); A or R2 fight; B, X, Y, L3, R3 Look, Take, Say, Ask,
   Yell; L1/R1 the weapons carried; Menu is Space, View the inventory; a pad taken away lets go
   of what it held. `tests/input.c` checks all of it through `sdl_pump` (34 checks). Not built:
   the d-pad's panel highlight, the L2 magic wheel and the pause list, which need drawing. Not
   tried with a real pad; SDL drops a pushed "pad removed" event for a pad it never opened, so
   that one is tested through `pad_reset` directly.
10. **Shop** (added 12 November 2026): `tests/e2e/shop.txt`, the first script from
    `make coverage`'s list of play no test reached. Julian jumps to the friendly inn west of
    Tambry (7 jumps west, 2 north), walks west to line up with its door and jumps onto it, so
    goes inside (region 8), and walks to the counter. With his 20 gold he buys a vial (5 left),
    buys food (2 left), which he eats ("feeling quite full", hunger 0), and can't afford arrows
    ("Not enough money!"); he talks to the tavern keeper ("Good Morning... Hope you slept
    well."), drinks the vial (Magic's healing branch: it's gone from his things) and walks back
    out to region 3. Seven dumps and three pictures. It matches in both art modes, under ASan,
    TSan, the release build and both `make uninit` builds. Measured with the coverage build: the
    `BUY` branches for an item, for food (and `eat`) and for too little money now run, and so do
    `MAGIC`'s checks and its `HEAL` case and `TALK`'s tavern keeper; buying arrows (`event(23)`)
    still doesn't, since the 20 gold don't stretch to a vial and arrows.
11. **Door** (added 12 November 2026): `tests/e2e/door.txt`, a locked door opened with a key,
    the first script to use the driver's new `give` step. Julian jumps north from Tambry (2
    east, 19 north), lands on the door of the small keep there and so goes inside (region 8).
    He is given a gold key and a green key, walks to the cabinet in the keep's north-west
    corner (one of six green-key cabinets inside; the region outside has six green-key stone
    doors too, all further in than a walk from a jump reaches), bumps it ("It's locked."), tries
    the gold key ("...but it didn't fit.": kept) and the green one ("It opened.": used up), and
    takes the Bird Totem from inside. Four dumps and three pictures. It matches in both art
    modes, under ASan, TSan, the release build and both `make uninit` builds. Measured with the
    coverage build: `KEYS` and `doorfind`'s opening path now run (29 of its 43 lines), and so do
    the cabinet's `change_object`. Using the totem inside does nothing (the 1987 code returns
    early indoors without the cheats), so it is left for a magic script.
12. **Magic** (added 12 November 2026): `tests/e2e/magic.txt`. Julian jumps east of Tambry
    as in script 3 and is given every magic item but the vial (script 10 drinks one). With four
    enemies near, he uses the jewel (`light_timer`), the orb (`secret_timer`), the ring
    (`freeze_timer`: the enemies stop), the skull (all four die: "They're all dead!"), the stone
    (away from a stone ring: nothing, and it isn't used up) and the totem (used up). Nine dumps
    and three pictures. It matches in both art modes, under ASan, TSan, the release build and
    both `make uninit` builds, and every `MAGIC` case now runs. Writing it found the totem's map
    undrawn: `bigdraw` was a stub, and so was `set_course` (section 1). With both translated
    (the same day) it was re-timed: the enemies now reach Julian by frame 525, so the items are
    used as they come (frames 475 to 585); the ring's freeze is dumped twice (nobody moves), the
    skull kills all four before they reach him, and the totem's map is a fourth picture.
13. **Inventory** (added 12 November 2026): `tests/e2e/inventory.txt`. In Tambry the test driver
    gives Julian every item as many times as the inventory shows it (342 in all: 45 arrows, 25
    of each key), and `I` opens it: a picture of every column and a dump; a key goes back to
    play and the town is drawn again (a second picture). Written with the fix that draws the
    items (section 2, item 18); before it the screen was black. It matches in both art modes.
14. **Mount** (added 12 November 2026): `tests/e2e/mount.txt`. The test driver gives Julian the
    sea shell and the golden lasso. He jumps eleven times east of Tambry (the shell does nothing
    in the land around it) and blows the shell: `get_turtle` and `load_carrier(5)` put the
    turtle in water about 300 pixels north (dumped). Back in Tambry, Ctrl+B calls the swan
    (`load_carrier(11)`); he walks onto it (`riding` 11) and flies southeast, then northwest,
    `set_course` mode 6 turning the swan's facing 4, 5, ... to the way it flies (the first
    play of mode 6 since its translation). Fight while fast: "Flying too fast to dismount.";
    slowed, fight again: he gets down. Eleven dumps and a picture in flight. Riding the turtle
    is left: it is placed in its own extent away from Julian, `active_carrier` falls back to 0
    while he is outside it, and within 50 frames an enemy takes its slot, so riding it needs a
    walk to that water with enemies about.
15. **Talk** (added 12 November 2026): `tests/e2e/talk.txt`, with the test driver's new `jump`
    step. Julian talks (Say) to each kind of person he can reach from Tambry: outdoors the
    beggar and the wizard; indoors (region 8, entered as in script 11) the king (and a yell at
    him from close by: "No need to shout"), Lord Trane the noble, two guards, the priest (who
    heals him; given the writ, a golden statue, then "I already gave the golden statue"), the
    princess, the sorceress (a golden figurine, then only her luck), the spectre in its crypt
    (there only at night: the 1987 cheat's Ctrl+F8 moves the time on 1000, fifteen times) and
    the witch. Eighteen dumps and three pictures (the throne room, the sorceress, the spectre).
    Every `TALK` case runs but the ranger's (regions 0 and 2), the ghost's (a dead brother's,
    there only after one has died) and the bartender's, which script 10 has.
16. **Rescue** (added 13 November 2026): `tests/e2e/rescue.txt`. Indoors as in script 11, a
    `jump` stands Julian below the princess's cell, and she pleads to be rescued. One step
    north puts him in her extent (type 83) while she is held (`ob_list8[9]` stat 3), and
    `rescue` (`fmain2.c`) runs. It shows both placards: Katra's name, then the king's gift.
    Fast play doesn't wait out their delays, so each placard shows for a set number of frames.
    Then the hall: Julian before the king, the princess beside the throne (her object turned
    to id 4), 100 gold, three of each key (items 16–21), the writ (item 28), and the king's
    speech. Freed, she has nothing to say, as in 1987 (the princess and king speak only while
    she is held). The status line keeps showing the old gold, since `rescue` never redraws it.
    He steps back into the cell, and nothing happens: there is no second rescue. Five dumps
    and three pictures (both placards and the hall).
17. **Turtle** (added 13 November 2026): `tests/e2e/turtle.txt`. As in script 14, Julian blows
    the sea shell east of Tambry and the turtle appears in the lake north of him. Outside its
    extent the turtle's slot soon goes to an enemy, so a `jump` puts him beside it at once:
    he is on it (`riding` 5). He swims north, the turtle carrying him at speed 3, to the far
    shore. The turtle stays in deep water (`px_to_im` 5), and he walks on without it
    (`riding` 0). Four dumps and a picture of him riding.
18. **Ranger** (added 13 November 2026): `tests/e2e/ranger.txt`. `jump` stands Julian by each
    ranger, and he talks to each one (Say). The one in the swamp (region 2) always says the
    dragon's cave is directly north. The three in region 0 each give its direction from where
    they stand, by their goal (`speak(53 + goal)`): south, east and west. Four dumps and two
    pictures.
19. **Ghost** (added 13 November 2026): `tests/e2e/ghost.txt`, with the test driver's new
    `luck` step. Julian's luck is set to 5, so his next death is his last: a death costs 5,
    and at 0 no fairy comes (`revive(TRUE)`). As in script 3, he is killed east of Tambry.
    His bones are left where he fell (global object 1), and his ghost stands near Tambry
    (global object 3). After the placards, Phillip sets out (`brother` 2) and talks to the
    ghost: "I am the ghost of your dead brother. Find my bones". He takes the bones: Julian's
    dirk is added to his (two), and the ghost is gone (stat 0). Four dumps (Julian dead,
    Phillip's start, the ghost, the bones) and two pictures. The pictures first showed the
    status line's leftovers, which are now fixed (section 2, item 20).
20. **Victory** (added 13 November 2026, from the second coverage run): `tests/e2e/victory.txt`.
    Julian has a sword and four glass vials. As in script 3, four enemies come at him east of
    Tambry. He turns west to meet them and fights, drinking vials (F3) as they wound him, then
    turns south-east to the last. He wins: `aftermath` (`fmain2.c`), called for the first time,
    reports "3 foes were defeated in battle." He searches each body (Take, with a `jump` to
    each, since a searched body stays the nearest and yields nothing more). He finds a bow and
    arrows twice, a mace and gold, and a sword and a bird totem. The dead lie in the 1987 death
    frame (`statelist[82]`, figure 39). Seven dumps and three pictures.
21. **Stones** (added 13 November 2026, from the second coverage run): `tests/e2e/stones.txt`.
    The Blue Stone carries Julian between the standing-stone rings (`do_option`, Magic 5).
    Given three stones, he is jumped to the middle of the ring in the swamp (`stone_list`'s
    first, sector 144). The ring he goes to is counted on from this one by his facing
    (facing + 1). Facing 0, he lands in the next ring, in region 5, and one stone is used.
    Turned to facing 3, he goes four rings on, to the one in region 3. Outside a ring the
    stone does nothing, and none is used. Five dumps and two pictures.
22. **Encounters** (added 13 November 2026, from the second coverage run):
    `tests/e2e/encounters.txt`. These are the extents that bring their creatures into being
    (types 60 and 61, `find_place`), and Julian is jumped into each one:
    - **The hidden valley** (type 60): the black figure guarding the shrine (race 7) appears
      and speaks. Julian steps out and back in, and none is loaded again, since one of its
      race is already there.
    - **The turtle eggs**, in the north (type 61): three snakes (race 4).
    - **The necromancer's extent** (type 60): the necromancer (race 9) appears, speaks and
      attacks. To get there, Julian jumps home and goes in by the keep's door as in script
      11; a jump can't take him indoors, only a door does.

    Six dumps and three pictures.

    It found a bug, fixed in `set_encounter`: a new enemy kept the frame index of whatever
    held its slot before, and is drawn once before the move code picks a frame. At the eggs a
    snake took the eggs' slot, and their object id (102) read past `statelist`, which
    AddressSanitizer caught. A new enemy now starts on the standing frame.
23. **A long day** (added 13 November 2026, from the second coverage run): `tests/e2e/day.txt`.
    Julian gives the beggar near Tambry 2 gold twice (Give, the gold slot): "Alms!", and his
    kindness grows from 16 to 17. Then hunger and weariness, with the test driver's `hunger`,
    `fatigue` and `vitality` steps setting each just short of a threshold, and the game's own
    tick (every 128 of `daynight`, about 256 frames) crossing it:
    - the first pangs and the first yawn (hunger 35, fatigue 70), then hunger 60 and 90;
    - hunger 104, where his vitality falls by 2;
    - Food carried, eaten at the next safe moment (hunger 50 to 21);
    - the stagger past hunger 120 as he walks;
    - passing out from hunger past 140 when weak: hunger back to 130, asleep until his
      fatigue reaches 0, each frame of sleep moving the time on 63;
    - and passing out from fatigue past 170, asleep until the next morning.

    Twelve dumps and three pictures: the beggar's answer, the hunger messages, the two
    collapses. About 47 seconds, the longest script: 2,750 frames.
24. **Chests and Look** (added 13 November 2026, from the third coverage run):
    `tests/e2e/chests.txt`. Julian opens containers (Take) and searches (Look), jumped onto
    each:
    - Outdoors near Tambry, a chest and four sacks, then a second chest. Their contents are
      random (`rand4`, then `rand8`); with these frames they come out as a magic item, two
      items, three keys, three of one item, two items again, and nothing. A Take a frame
      earlier or later gives others, so the frames are chosen, not arbitrary.
    - Indoors, by the keep's door as in script 11: Look where nothing is hidden, a brass urn,
      an apple put away for later (he isn't hungry), another eaten (hunger set to 20), and
      Look beside a hidden object, which he then takes: 50 gold pieces.

    Fourteen dumps and two pictures (the three keys; the hidden object found).
25. **The dragon and fiery ground** (added 13 November 2026, from the third coverage run):
    `tests/e2e/dragon.txt`.
    - *The lava*, on the Plain of Grief (region 6, where `fiery_death` is set): Julian walks
      onto it, the heat (his environ) rises and his vitality falls until he burns (the fire
      frame, 0x58) and dies; the fairy brings him back. Given the Rose (item 23), he walks
      further onto it unharmed.
    - *The dragon*: jumped onto the dragon cave's door, he is taken into the dungeons (region
      9) and jumped into the dragon's extent (type 70, `load_carrier(10)`). It breathes fire;
      with a bow, fire tapped, he shoots it dead (its dying and dead frames). Its fire pushes
      him back out of a sword's reach, so a bow it is; the test driver keeps his vitality up.

    Ten dumps and four pictures: burning, with the Rose, facing the dragon, the dragon dead.
26. **The astral plane** (added 13 November 2026, from the third coverage run):
    `tests/e2e/astral.txt`. From the dragon cave, Julian is jumped into the Spirit Plane
    (extent type 52, region 9) and at once onto a patch of its floor, before the void takes
    him. Its creatures (race 8) appear over the void, out of reach; he shoots until his arrows
    are spent, and two die (race 8's dying and dead frames). Then he walks off the floor and
    falls (the FALL state's frames, 2 luck), and the fairy brings him back at the cave's door.
    The spot on the floor is chosen: creatures are placed only where `set_loc` finds plain
    ground 150 to 213 pixels away, which from most of the floor it never does.

    Nine dumps and two pictures: on the floor, shooting; falling.
27. **A bed, the turtle and the spectre** (added 13 November 2026, from the third coverage
    run): `tests/e2e/bed.txt`.
    - *The turtle*: called with the shell as in script 17, Julian talks to it ("Just hop on my
      back").
    - *A bed*: indoors by the keep's door, he stands on a bed in the inn: "Julian is not
      sleepy". With his fatigue set to 100 he lies down, sleeps and wakes.
    - *The spectre*: at night (Ctrl+F8), in the crypt, he gives it the bones (Give, the Bone):
      the spirit rests and leaves a crystal shard.

    Nine dumps and three pictures: the turtle's answer, asleep, the spectre's thanks.
28. **The necromancer and the Talisman** (added 13 November 2026, from the fourth coverage
    run): `tests/e2e/necromancer.txt`. The end of the quest by play. From the dragon cave,
    Julian is jumped into the necromancer's arena (extent type 60, region 9); the necromancer
    (race 9, 50 vitality) appears and speaks his threat. Only a bow or a wand hurts him
    (`dohit`), so Julian stands facing north with the bow, shooting, and hits him each time he
    crosses in front, the test driver keeping Julian's vitality up. He dies, turns into a
    farmer (race 10, unarmed) and leaves the Talisman; the shooting stops there. Jumped onto
    the Talisman, Julian takes it, which wins the game (`quitflag`, `win_colors`): the placard,
    the homecoming at sunrise fading to night, and the game ends by itself with 0.

    Seven dumps and four pictures: the arena, the placard, the homecoming, its fading.
29. **The painted map's ground** (added 15 November 2026, item 25): `tests/e2e/ground.txt`,
    four parts. A checksum of the painted ground and tiles (`ground`) in eight places. (It and
    script 30 were first numbered 20 and 21, which victory and stones already had.)
30. **The art switched** (added 15 November 2026, item 26): `tests/e2e/artswitch.txt`. The art
    switched in the opening, in play and over the inventory, which went blank.
31. **Pacing** (added 15 November 2026, from the fifth coverage run): `tests/e2e/pace.txt`.
    The turns kept by the clock on a pretend 120 Hz screen (`screen`), and taking at least
    their time (`paced`); a walk, so the dump is the walk script's play.
32. **A pad plugged in and pulled out** (added 15 November 2026, from the fifth coverage run):
    `tests/e2e/hotplug.txt`. Twice, each time mid-walk: Julian stops each time. Without the fix
    (the pad kept by its instance) the second dumps differ: he walks on.
33. **The keyboard through SDL** (added 15 November 2026, item 31): `tests/e2e/keys.txt`, with
    the driver's `sdlkey` and `port` steps. With the art set to the 1987 one first, so either
    art run gives the same files: F10, F12 and ` turn the painted art and smoothing on and save
    a screenshot (`port1.txt`); F10 and F12 again turn both off, and Ctrl+F10, the 1987 cheat,
    leaves the art alone and prints the coordinates (`port2.txt`); Cmd+comma (Settings, which
    can't open headless) reaches nothing in the game; I, through the key table, opens the
    inventory (a picture and a dump); and Ctrl+C ends the run, which has no quit step.

### What could make runs flaky, and how to pin it down

- **Random numbers**: deterministic because nothing reseeds the game's generator and nothing
  else draws from it (it has its own state, `rand_r`; the shared `rand()` let libdispatch's
  threads take numbers, depending on timing). Goldens are tied to the C library: macOS's
  generator differs from glibc's. A test build could swap `ft_rand` for a
  fixed generator, but that changes play if done in the game itself; leave that to Paul. (The
  1987 generator is the obvious candidate, and its seed is in a comment at `fmain.c:752`.)
- **Real input**: with a real window, mouse moves and focus events reach `sdl_pump`. The dummy
  driver has none.
- **Wall-clock delays**: only change how many times `sdl_pump` runs in `Delay`, which has no
  effect when events come from the script. `FTA_FAST` removes them.
- **The audio thread**: the music runs on SDL's audio callback (`gdriver.c`'s `music_mix`),
  under the audio lock, and every call the game makes into the driver takes the lock. `make tsan`
  (section 5) checked it: one race, now fixed. The callback read the game's instrument table
  (`new_wave`) directly, and `setmood` (1987 code) changes instrument 10 below ground, which the
  Amiga's interrupt could read safely between two instructions but a thread can't. The driver
  now plays from its own copy, taken under the lock in `init_music`, `setscore` and
  `playscore`, which `setmood` calls straight after the change, so the music is the same. With
  the dummy audio driver it still runs in real time.
- **Uninitialised locals**: the port has already found one (`cycle`). macOS has no
  MemorySanitizer, but clang's `-ftrivial-auto-var-init=pattern` against `=zero` gives a cheap
  check: run the same script both ways, and any difference in the dumps is an uninitialised read.
  **Built** as `make uninit` (section 5), 12 November 2026: none found.
- **Vsync**: game speed follows the display, but the dummy renderer doesn't wait, and steps
  are counted in frames, so that doesn't matter here.

## 5. Tooling

- **`make asan`**: `-g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined` into
  `build/asan/`, without `-Werror` (or with `-Wno-error=deprecated-declarations` until the
  `sprintf`s become `snprintf`), plus the `libSDL3.dylib` symlink. Use it for every E2E run.
  It finds overruns and use-after-free, not leaks: LeakSanitizer isn't supported by Apple clang
  on arm64. **Added** (11 November 2026) as described, with `-Wno-deprecated-declarations`; it
  links `build/asan/fta` and puts the symlink beside it. Run headless for 25 seconds, it played
  the opening, quit on SIGTERM and saved its quit screenshot, with no ASan or UBSan report.
- **`make tsan`** (added 12 November 2026): `-g -O1 -fno-omit-frame-pointer
  -fsanitize=thread` into `build/tsan/`, linked to `build/tsan/fta` with the `libSDL3.dylib`
  symlink, for data races between the game and the sound thread (the only other thread the
  port starts: SDL's audio callback). Run the scripts with it: `make tsan`, then
  `E2E_BIN=build/tsan/fta make e2e` or `LEAKS_BIN=build/tsan/fta make leaks-quick`. A race
  is reported on stderr and the game then exits with 134, so the script fails. **Checked:**
  before the fix it reported the `new_wave` race (section 4, "The audio thread") in the two
  scripts that go below ground (dungeon, witch). After it, all ten scripts and the leak round pass
  with no report, with the dummy audio driver and with the real one (Core Audio, the device
  opened, so the callback ran as in play), and two scripts with the painted art had no report
  either (but see "Play that changed when frames were very slow" under Open questions). Not in
  `make test`: the 1987-art scripts take about a quarter longer under it, and the painted art
  crawls (17 minutes for the regions script).
- **`make uninit`** (added 12 November 2026): builds the game twice with
  `-ftrivial-auto-var-init`, into `build/pattern/` (every local variable starts as a junk
  pattern) and `build/zero/` (as zero), and runs every E2E script on both. A script that reads a
  local before setting it plays differently on one of them, and fails against its golden state.
  About six minutes, so not in `make test`; run it after changing the 1987 code or before a
  release build. **Checked both ways.** All ten scripts pass on both builds, so nothing on their
  routes reads an uninitialised local. With the 1987 `cycle` put back in a scratch build (declared
  in the loop, with its address taken so the compiler can't warn), the fight script fails on
  both, with different dumps on each. The plain 1987 form doesn't even compile now: clang's
  `-Wuninitialized` is on with `-Wall` and an error with `-Werror`, so this check is for what the
  compiler can't see (a local set through a pointer, or on only some paths through a call). It
  covers locals only, not `malloc`ed memory, and with the 1987 art: the painted art's locals only
  change the picture, which painted runs don't compare.
- **`make leaks`** (added 11 November 2026): builds `fta` as usual and runs `tests/leaks.sh`,
  which starts the game **in a real window** (the dummy driver hides the cursor leak) under
  `MallocStackLogging=1`, with `FTA_LEAK_TEST` set. That setting, read by `leak_test_tick`
  (`fmain2.c`, called from `sdl_endframe`), reloads the objects sheet and the current enemies'
  sheet every 25 frames once play has loaded them, so a sheet leak shows within the run. The
  window is open for about two and a half minutes.
  1. **Growth.** `heap -s <pid>` at 90 and 150 seconds. **Pass: the heap grows by no more than
     256 KB between them, and the `NSCursor` count doesn't grow at all.**
  2. **Leaks.** `leaks <pid>` on the live game. **Pass: no stack frame of a leaked block in the
     game's own code, and every root leak of a type listed in `tests/leaks-baseline.txt`**,
     today only `NSXPCConnection` (288 blocks, 18.4 KB, AppKit's own). Compared by type, not by
     count, so a macOS update changing the number doesn't fail the run.
  3. The `heap` and `leaks` reports stay in `logs/leaks/`, so a failure comes with the stacks.
  Settings: `LEAKS_HEADLESS=1` (no window and no cursor check), `LEAKS_FIRST`, `LEAKS_SECOND`,
  `LEAKS_LIMIT_KB`, and `LEAKS_BIN` to check another build.

  **Checked both ways.** On the current code it passes: the heap grew 61 KB between the samples,
  live cursors stayed at 5, and the run made 247 sheet loads. On a scratch build with the two
  fixes reverted (and the test switch kept) it fails on both counts: the heap grew 8.2 MB and
  live cursors went from 3,608 to 7,100.

- **`make leaks-regions`** (added 12 November 2026): the same check, with `LEAKS_SCRIPT` set,
  plays `tests/leaks-regions.txt` through the test driver instead of reloading sheets. In
  painted art, Julian jumps (the 1987 Ctrl+arrow moves) to the corner where regions 2, 3, 4 and 5
  meet and laps it, loading a region at every jump. The samples are at 180 and 300 s
  (`LEAKS_FIRST`, `LEAKS_SECOND`), not 90 and 150: about 60 painted creature sheets (147 KB each,
  some 9 MB, `hires_attach`) load together at the first encounter, which came anywhere between
  70 and 150 s in four runs. They are loaded once and kept, so the heap then stays flat (measured
  every 30 s from 120 to 360 s). **Checked both ways.** On the current code it passes: the heap
  grew 2 KB between the samples over about 65 laps (260 region loads). On a scratch build that
  keeps 16 KB at each call of `load_new_region`, still reachable (as the sheet leak was), it fails
  on growth alone: 11.4 MB between the samples, with `leaks` finding nothing new. (Frame rates
  under `MallocStackLogging` vary from run to run, so the number of laps does too.)

- **`make leaks-quick`** (added 12 November 2026), the last step of `make test` (not under
  ASan, whose allocator is its own): headless and without waiting, about 70 seconds, with no
  `MallocStackLogging`. The game measures its own heap: two test driver steps, `heap mark` and
  `heap check KB`, read the bytes in use in every malloc zone (`malloc_zone_statistics`), and
  the run exits with 5 if the heap grew by more than KB since the mark. `tests/leaks-quick.sh`
  plays `tests/leaks-quick.txt` in a fresh folder, as the E2E runs do, so its saved game doesn't
  touch the player's. The script plays a round twice, marking the heap between: save in slot 0;
  die to the witch (script 7's route) and be revived by the fairy; load slot 0, which gives back
  his luck, so the rounds never run out of lives; jumps to the corner of regions 2 to 5 and laps
  of it (6, then 12); the painted art for 90 frames and back; and load again. The first round
  fills the caches. Each death, revive and load was checked with state dumps in a scratch run.
  **Checked both ways.** On the current code the heap grew 0 KB in each of four runs (limit
  128 KB). It fails on a scratch build that keeps 16 KB at each call of `load_new_region` (3 MB
  grown) and on one that keeps 256 KB at each `revive` (256 KB grown: one death in the measured
  round, so a smaller leak per death passes; the windowed checks are for those).

- **`make leaks-paths`** (added 12 November 2026), a step of `make check`: the same script
  under `leaks --atExit`, which names every block nothing points to when the game quits, and the
  stack that allocated it, however rarely it happened. `tests/leaks-paths.sh` runs it headless
  and without waiting in a fresh folder, about 75 seconds, and judges the report as `make leaks`
  does (`tests/leaks-report.sh`, shared by both): no leaked block allocated through the game's
  own code, and only root leak types in `tests/leaks-baseline.txt`. **Checked both ways.** The
  current code: 0 leaks. A scratch build losing 48 bytes at each `revive`: 3 leaks found,
  traced to `revive` (`fmain.c`), and it fails, while `make leaks-quick` on the same build
  passes (0 KB grown). One losing 48 bytes at each `savegame` (saves and loads): 6 leaks, fails.

  **Still to do:** the cursor check (a window only) doesn't see saving, reviving or art
  switches. A hidden window (`SDL_WINDOW_HIDDEN` behind an `FTA_HIDDEN` setting) would keep it
  off the screen; *untried whether Cocoa still makes cursors for a hidden window.*

  Run `make leaks` before a commit that touches the SDL layer, `hires.c`, `paintmap.c` or
  loading, and in `tests/check.sh`. It takes a couple of minutes in a window, so it isn't part
  of `make test`; `make leaks-quick` is.
- **`make analyze`**: `clang --analyze` over the files, output to `build/analyze/`; 24 findings
  today, so record that as the baseline and fail only on new ones. **Added** (11 November
  2026): 8 findings now, recorded in `tests/analyze-baseline.txt` without line numbers (so
  moving code doesn't trip it); a finding not in the list fails the run and is printed. When a
  fix removes one, take its line out of the baseline. Homebrew's `llvm` would add
  `scan-build` (HTML reports) and `clang-tidy`. If `clang-tidy` is added, run it on the modern
  files only, with `bugprone-*`, `cert-*` and `clang-analyzer-*`.
- **`make check`** (`tests/check.sh`, added 11 November 2026): the debug build, `make test`,
  `make analyze`, `make e2e`, the ASan build with its unit tests and the e2e scripts under it,
  then `make release`, stopping at the first failure. About two and a half minutes;
  `tests/check.sh --quick` stops after the analyser. `make leaks` stays out: it needs a window
  and two and a half minutes of its own. **Brought up to date** (12 November 2026): it now also
  plays the e2e scripts on the release build (the kind of build the Apple TV runs), and
  `make check-full` (`tests/check.sh --full`) adds the e2e scripts under `make tsan` and
  `make uninit`; each step prints how long the run has taken. Measured in one full run, all
  passing: `--quick` (build, `make test` with its leak check, analyser) about three and a half
  minutes, `make check` about twelve, `make check-full` about 26 (`make leaks-paths`, added to
  `make check` later the same day, adds about a minute and a quarter to both). Use `--quick` while working,
  `make check` before a commit, and `make check-full` before merging into `appletv` or a
  release.
- **`make coverage`** (`tests/coverage.sh`, added 12 November 2026): which lines the tests
  run. It builds the game and the unit tests with Clang's coverage counters (`CONFIG=coverage`,
  `-fprofile-instr-generate -fcoverage-mapping`, into `build/coverage/`), runs the unit tests,
  the quick leak round and the e2e scripts with both art modes, and merges the counts:
  `build/coverage/report.txt` (per file), `functions.txt` (per function) and `html/index.html`
  (each file, the lines never run marked). About 13 minutes (43 by the fifth run, 16.5 by the sixth); `COVERAGE_ART=original` skips the
  painted runs, about 4. A report, not a check: it is in neither `make check` nor
  `make check-full`, and nothing fails on a low number. Xcode's `llvm-cov` and `llvm-profdata`,
  nothing to install.

  **First run** (12 November 2026, every test passing): 73% of the lines run (6,891 of 9,485),
  86% of the functions. By file: `paintmap.c` 94%, `pad.c` 94%, `fsubs.c` 90%, `gdriver.c` 91%,
  `xbr.c` 91%, `hires.c` 88% (61% with the 1987 art alone), `amigaos.c` 81%, `testdrive.c` 81%,
  `sdlsubs.c` 75%, `fmain2.c` 74%, `fmain.c` 61%, `settings.m` 2% (it needs a window).

  **Second run** (13 November 2026, after e2e scripts 10–19): 81% of the lines run (7,929 of
  9,797), 89% of the functions. `fmain.c` 78% (from 61%), `fmain2.c` 82% (from 74%), the rest
  about as before. The longest stretches never run, in `fmain.c`: searching a dead foe's
  body and what it yields (some 120 lines in `do_option`, Take), with `aftermath` (`fmain2.c`,
  never called: no script wins a fight); the bird and turtle extents' forced encounters (types
  60 and 61); the dying and dead foes' frames; a magic item's use at sector 144; hunger and
  weariness over a long day; and Give (gold to the beggar). `copy_protect_junk` and the
  developer-only picture dumps in `sdlsubs.c` are never run on purpose.
  Script 20 (victory) followed the same day, for the first of these, and script 21 (stones)
  for the magic item at sector 144, and script 22 (encounters) for the extents of types 60
  and 61, and script 23 (a long day) for hunger, weariness and Give.

  **Third run** (13 November 2026, after e2e scripts 20–23): 84% of the lines run (8,224 of
  9,818), 90% of the functions. `fmain.c` 84% (from 78%), `fmain2.c` 86% (from 82%), the rest
  about as before. Every function in `fmain.c` now runs. The longest stretches still never run
  are all play no script reaches yet. In `fmain.c`:
  - *Containers*: opening a chest, an urn or sacks (`announce_container`) and their random
    contents, some 60 lines in `do_option`'s Take; also picking up an apple.
  - *Look* (Items, Look): searching for hidden things nearby. Script 24 followed the same
    day for these two.
  - *The dragon*: its frames and its fire.
  - *The astral plane* (extent type 52): its creatures (race 8) and falling into the void
    (the FALL state's frames).
  - *Fiery ground*: the lava's damage (`fiery_death`, without the protecting item) and the
    burning foes' frames.
  - *A bed*: lying down on a sleeping spot (events 25 and 26).
  - *Smaller ones*: talking to the turtle, giving the bone to the spectre, the `-pixelmap`
    argument, the EVADE tactic, a speech with no place to break a line.

  Scripts 25 (the dragon and the lava), 26 (the astral plane) and 27 (a bed, the turtle and
  the spectre) followed the same day for the rest but the last three.

  **Fourth run** (13 November 2026, after e2e scripts 24–27): 87% of the lines run (8,540 of
  9,818), 91% of the functions. `fmain.c` 91% (from 84%), `fmain2.c` 87%, `hires.c` 92%; the
  rest as before. No stretch of `fmain.c` longer than 12 lines is left unrun. What is:
  - *The end of the quest*: the necromancer killed (he becomes race 10, unarmed, and leaves
    the Talisman) and the Talisman taken, which wins the game (`quitflag`, `win_colors`). Script 9 shows the ending by
    the `-ending` argument, not by play.
    Script 28 (the necromancer and the Talisman) followed the same day.
  - *Small pieces of play*: sinking in the swamp at sector 181 (which drops the hero into the
    dungeons), the scrap of paper, the wand's bolts, the raft following him, a door's other
    opened tiles, the witch's and necromancer's areas (`xtype` over 80) while shooting.
  - *Developer paths*: the `-pixelmap` argument (the test driver's `art` step sets the map's
    mode itself, so only its two lines of parsing are missed), the '.' cheat, `MAP_FLUX`.
  - *The EVADE tactic*: reachable (an armed foe below 6 vitality picks it half the time when it
    rethinks), but no script's foe lives long enough at that vitality. As written in 1987 it
    follows `anim_list[i + i]`, not `i + 1`: for the foe in slot 4, slot 8.
  - *A line with no space to break at* (`extract`): no message the game has can reach it, so
    `tests/text.c` now wraps two made-up ones, a word longer than a line alone and after a
    name, and pins where it is cut (at 37 characters, nothing lost).

  **Fifth run** (15 November 2026, after scripts 28–30 and two days of new code: the painted
  map's grain and row rules, `par.c`, `pace.c`, `sdl_smoothed`, `show_inventory`): 88% of the
  lines run (8,919 of 10,157), 92% of the functions. `fmain.c` 91%, `paintmap.c` 94%,
  `pace.c` 97%, `par.c` 100%, `sdlsubs.c` 82%. It took 43 minutes, not 13: script 29's eight
  places in both arts, and the e2e scripts under the coverage build. Of the new code, three
  things never ran, and are now run or gone:
  - *`paint_ground`'s branch for ground of one kind*: `compose_rows` takes those pixels itself
    since the appletv speed-up (`page_uniform`), so it was dead. **Removed**: the blend gives
    that kind's own texture exactly there (each share is the whole, and none is kept), so the
    pixels can't change; script 29's sums are unchanged.
  - *Pacing in the game*: every e2e run is fast, and the Mac's screens are 60 Hz, so only
    `tests/pace.c` ran `pace.c`, and nothing ran `sdl_endframe`'s waiting or
    `pace_ask_screen`. The test driver's `screen HZ` step pretends a screen and turns fast
    off; script 31 (`tests/e2e/pace.txt`) walks at a pretend 120 Hz.
  - *A pad plugged in and pulled out* (`controller_added`, `controller_removed`): the test
    driver's `pad attach` and `pad detach` use SDL's virtual joystick, so the game gets SDL's
    own events. Script 32 (`tests/e2e/hotplug.txt`) found a bug: the game kept a pad by its
    device index, but SDL names a pulled-out pad by its instance, which differs from the
    second pad on. So a pad pulled out mid-walk the second time was never let go: Julian
    walked on, and the closed pad stayed in `sdl_controller`. It keeps the instance now, as the
    appletv branch already did (`6ded384`).

  Left unrun on purpose: F10 and F12 (`port_key`; script 33 runs them since, item 31): the test driver's keys go into the game's
  key buffer, not through SDL, and its `art` step does what they do; and the out-of-memory and
  failed-load paths.

  In `fmain2.c` the rest is on purpose, as before: `copy_protect_junk`, `cursor`, the
  developer's position display.

  In `fmain2.c`, what isn't run is mostly on purpose: `copy_protect_junk`, `cursor` (a stub)
  and the developer's position display. `settings.m` (2%) needs a window, as before.

  **Sixth run** (15 November 2026, after items 28 and 29): 88.8% of the lines run (9,024 of
  10,167), 94.2% of the functions (22 never run, from 31), 71.1% of the branches. In 16.5
  minutes, not 43. `sdlsubs.c` 92% (from 82%): `pace_ask_screen`, `sdl_endframe`'s waiting
  and the pad's coming and going now run; the deleted functions are off the list. The 22 left
  are all known: the copy protection and the other 1987 code kept above, `draw_sprite`,
  `AllocRaster`, `fta_debugger_attached`, and the Settings window (`settings.m`, 2%), which no
  test opened. That last is item 30: unit test 15 now runs it.

  **What play the tests never reach.** Most of what's missed is the game itself, in `fmain.c`'s
  `main` (763 lines) and `do_option` (523 of its 637), not the port's code:
  - *Menus*: every magic item (no script carries one: `MAGIC` stops at "if only I had some
    Magic!"), talking to anyone in particular (each `TALK` case), giving (`GIVE`), keys and
    doors (`KEYS`), and buying (the scripts' `BUY` finds no shopkeeper near).
  - *Whole functions never called*: `eat`, `rescue` (the princess), `load_carrier` and
    `get_turtle` (the turtle, the swan and the other mounts), `announce_container` and
    `announce_treasure` (chests and treasure), `change_object`, `leave_item`, `move_extent`,
    `colorplay`.
  - Also never run, and not needing a test: the security questions (`copy_protect_junk`,
    `question`; switched off), the Amiga disk calls in `hdrive.c`, the asset dumpers in
    `sdlsubs.c` (`save_png_*`, `print_*_info`: developer tools), pads being plugged in or out
    (`controller_added`, `controller_removed`: the scripts use a pad that is there from the
    start), and the painted `draw_sprite` path.

  So the next e2e scripts, in order of what they'd cover: a shop (buy food, eat it, buy a
  weapon), a door with its key, a magic item used (the scripts can't hand one over yet: a save
  made by a script that has picked one up, or a `give` step in the test driver), talking to
  each kind of person, a mount, and the rescue. Each would also guard the painted art for what
  it shows.
- **Stricter warnings, modern files only**: add `-Wshadow -Wcast-align -Wstrict-prototypes`
  for `hires.c`, `paintmap.c`, `xbr.c`, `sdlsubs.c`, `amigaos.c` through per-object `CFLAGS` (the
  Makefile already does this for `-O2`), and leave the original files at `-Wall -Wextra`.
  **Done in part** (11 November 2026): `-Wstrict-prototypes` is on for `hires.c`, `xbr.c`,
  `sdlsubs.c`, `amigaos.c` and `testdrive.c` (one fix: `get_from_keybuf(void)`). Measured
  first, the other two aren't worth it: `-Wshadow` gives 23 hits on those files, every one a
  local named like a 1987 global (`v`, `i`), and `-Wcast-align` gives 5, all SDL pixel-buffer
  casts that are aligned in practice. `paintmap.c` is left out while the map work is going on
  in it (it has 2 warnings of its own at the stricter level). **Done** (14 November 2026, item
  21): all three are on for every modern file, `paintmap.c` and `pad.c` included, after the
  shadows were renamed and the casts put through `pixel_row`.
- **`-fsigned-char`** in `CFLAGS` for every build. Done.
- **Formatting.** A `.clang-format` exists (Xark's: Allman braces, aligned declarations,
  100 columns), and the original files were already put through it in November 2024 ("clang-format
  all the things"), so it is now the house style for the original code too. `clang-format` isn't
  installed (`brew install clang-format`). A `make format-check` running `clang-format --dry-run
  --Werror` on changed files only would keep new code in step without touching untouched
  original lines. `hires.c`'s table (163 lines over 100 columns) would be its first complaint;
  leave it until the painting settles. Never reformat a whole original file in the same commit as
  a fix, so blame and diffs stay readable.
  **Done** (14 November 2026, item 22): `clang-format` 23.1.5 is installed (Homebrew), and `make
  format-check` runs `git clang-format --diff` on the C lines changed since `FORMAT_BASE` (`HEAD`
  by default, so what isn't committed yet; `FORMAT_BASE=origin/modernization` for the commits not
  yet pushed). It is step 0 of `make check`, and is skipped in a scratch copy without git. One
  change to `.clang-format`: `ReflowComments: false`, as reflowing joined two shell commands in a
  tool's usage comment into one wrong line. `settings.m` isn't checked (`.clang-format` has no
  Objective-C section).
- **A local check script** (`tests/check.sh`), the nearest thing to CI on one machine, run before
  a commit: `make`, `make test`, `make analyze` against the baseline, `make leaks`, the E2E
  smoke scripts under ASan in both art modes, and `format-check`. Each step builds in its own `build/` directory, so
  it doesn't disturb a game being played or another session's `make`.

## 6. Order of work

Each step lands on its own, with Paul's go-ahead for each commit.

1. **Build directories and targets. Done** (11 November 2026): objects in `build/debug/` and
   `build/asan/`, `-MMD -MP`, the `asan` and `analyze` targets (`test` was already in), and no
   `killall` in `debug`. No source changes; `fta`'s code is unchanged and `make test` passes.
2. **The test runner and the pure tests** (unit tests 1–4, 6, 7, 9). No game changes.
   **Done** (11 November 2026), with 5 as well: nine tests in `make test`, passing with and
   without ASan. The last two, 12 (`tests/kinds.c`) and 13 (`tests/frames.c`), followed on 12
   November 2026, so every unit test in section 3 is in: fourteen programs in `make test`
   (fifteen with `tests/course.c`, the same day: `set_course` against the assembler).
3. **Macro fixes in `amigaos.h`. Done:** release and no-log builds compile; `ASSERT` logs and
   carries on outside a debugger, `CHECK` quits cleanly.
4. **`c_string`. Fixed,** and its unit test (5) is in (`tests/cstring.c`).
5. **The test driver** (`testdrive.c`, `FTA_SCRIPT`, `FTA_FAST`, state dump, watchdog) and
   scripts 1, 2 and 4, with goldens recorded from the current game. **Done** (11 November
   2026): `make e2e`, described under section 4's "As built". Under ASan it found two bugs at
   once, both fixed: the menu keys read past `letter_list`, and `map_adjust` shifted negative
   numbers.
6. **Leaks. Done:** the two leaks are fixed (`5a19049`, `fa25b12`), and `make leaks` with its
   baseline is in; it fails on a build with the fixes reverted and passes on the current code.
   `make leaks-regions` (12 November 2026) drives it through some 260 region loads with the
   painted map and passes, and fails with a deliberate leak at each load. `make leaks-quick`
   (the same day) ends `make test`: a headless round of saving, dying and reviving, loading,
   region crossings and art switches, measured by the game itself; it fails with a deliberate
   leak at each region load or each revive. `make leaks-paths` (the same day, in `make check`)
   plays that round under the `leaks` tool, so a leak that happens once is caught too; it fails
   with a deliberate 48 bytes lost at each revive or each save. Left: the cursor check, which
   needs a window, doesn't see saving, reviving or art switches.
7. **Saves. Fixed** (named variables, a format tag, clamped counts), and kept fixed by unit
   test 14 (`tests/save.c`) and script 5 (`tests/e2e/save.txt`), both done. A damaged save
   now loads nothing, rather than half loading or crashing (unit test 14 above).
8. **The witch's `ASSERT(0)`. Fixed**, and her beam drawn, and seen in play by script 7
   (`tests/e2e/witch.txt`).
9. **Characterisation tests for the original code**: done: map and collision lookups (11),
   text wrapping (10) and number printing (8).
10. **Safety fixes in the original code**: done (the aligned big-endian reads, `newx`/`newy`'s
    direction check and the unchecked `fread`s).
11. **Logging levels**: done (item 8). E2E comparisons that rely on log text should run with
    `FTA_LOG_LEVEL=2`, or switch to state dumps.
12. **Smaller modern fixes**: done. `MAX_DRAWS` is logged when hit; `paintmap.c`'s
    `MAX_KINDS` and `MAX_RULES` come with the map work. (`OpenFont`'s leak and unchecked
    `calloc`s and `make_yuv`'s unchecked `malloc` are fixed, item 10.)
13. **Later, when the art settles**: `hires.c`'s table as data, splitting the large modern
    functions. The `ORIGINAL_*` branches didn't need to wait (they are about where the 1987
    data was loaded from, not the art): **deleted** on 12 November 2026. The list of deliberate
    deviations from 1987 is **written** (12 November 2026, "Deviations from the original
    already in the port"), the Apple TV-only ones included.
14. **E2E scripts for the play the tests never reach**: a shop, a locked door, a magic item,
    talking, a mount, the rescue; from `make coverage`'s first report (section 5, 12 November
    2026), where 61% of `fmain.c` runs. The shop is **done** (script 10, 12 November 2026), with a
    vial drunk and the tavern keeper talked to on the way, and so is the door (script 11, the
    same day), with the test driver's `give` step for the keys, and magic (script 12, the same
    day): every item used, and a mount (script 14, the same day): the turtle called, the swan
    ridden, and talking (script 15, the same day): every kind of person near Tambry, and the
    rescue (script 16, 13 November 2026): both placards, the king's gift, no second rescue.
    Riding the turtle (script 17), the rangers (script 18) and a brother's ghost (script 19)
    followed on 13 November 2026, which completes the list.
15. **The two untranslated routines** (section 2, items 16 and 17): **done** (12 November
    2026, at Paul's request). `set_course` is translated word for word from the assembler and
    checked by unit test 15 (`tests/course.c`: every mode from 6 starts to 1225 targets against
    a register-level model of the listing, the random draw followed with a copy of the
    generator; 58,811 checks, of which the stub failed 57,986). Where the listing's C comment
    and its code differ, the code is followed: mode 2 swerves by 1, not 2, and bit 1 of the
    draw picks the side. `bigdraw` draws the totem's map into the page being drawn (288 x 144,
    each tile one pixel in its terrain colour, each line twice) and, with the painted art,
    forgets the painted figures recorded on that page (`hires_begin_page`), which were otherwise
    drawn over the map. Four e2e scripts changed and were recorded anew: fight and magic
    rewritten (above), regions and witch only in the creatures' positions and the scattered
    objects (`set_course` draws from the same generator they are placed with).
16. **The inventory screen** (section 2, item 18): **done** (12 November 2026, at Paul's
    request, from an audit of the code for anything else stubbed or unfinished). It found the
    rest deliberate, harmless or already listed: `make_mask` has no caller; the blitter and
    disk waits have nothing to wait for; the `#if 0` blocks are chosen; the joystick TODO in
    `decode_mouse` is stale (`pad.c` sets `keydir`); `an->state = STILL` is listed among the
    departures. `do_option` now copies each item from `seq_list[OBJECTS].surface`, row
    `image_number * 16 + img_off` (1987's `* 80` counted five planes of 16 rows), the sheet's
    see-through 255 written as 0, and no longer turns `pagea` (the opening's page) into a 16 x
    8000 bitmap. With the painted art each item is a painted frame recorded on the page
    (`hires_record`, all of it shown), after `hires_begin_page` forgets the figures; up to 342
    items, so `MAX_DRAWS` went from 96 to 352. The painted ground (`paintmap_compose`) is left
    off while the page shows the inventory or the totem's map (`viewstatus` 4 or 1): pixels of
    either that happened to match their tile's colour were painted as ground. Script 13; the
    menus and pad scripts' inventory pictures now show Julian's dirk, and unit tests 3 and 13
    (`limits`, `frames`) test the new limit.
17. **JAM1 text** (section 2, item 19): **done** (12 November 2026, at Paul's request, from a
    second, wider audit: every 1987 function and assembler routine against the port's, every
    commented-out line of `fmain.c` and `fmain2.c`, the Amiga library stand-ins). The rest was
    done or chosen: the functions missing are the copy protection, the Amiga input handler and
    devices, the IFF loaders (`unpack_png` instead), `waitnewdisk` (saves go to files) and two
    music routines 1987 never called; the commented-out lines are Amiga memory, disk and copper
    handling, with the port's own call beside each one that mattered; the music driver's six
    "TODO" headings are implemented below them; `Move` and `SetRast` work despite their
    leftover `(void)` lines. `Text` (`amigaos.c`) now fills each letter's box with the
    background pen only in JAM2; in JAM1, as `SetDrMd` asks for the totem map's "+"
    (`fmain.c`, the Bird Totem) and `map_message`, it draws the letter's pixels only. The
    totem map showed a black square where the hero's cross flashes; script 12's totem picture
    is recorded anew. `map_message` writes on black with a black background pen, so nothing
    else changed.
18. **The status line's leftovers** (section 2, item 20): **fixed** (13 November 2026, at
    Paul's request, found by script 19). After Julian's death, Phillip's figures showed parts
    of Julian's (Lck 0 under 35, Vit 0 under 20, Wlth 20 under 15). There were two slips in
    the port, and each is now as the Amiga does it:
    - `Text` (`amigaos.c`) in JAM2 filled only each letter's own bitmap width with the
      background, not its whole advance. In the proportional font, the gaps between the
      letters kept the old pixels, which showed through the painted letters' clear ink.
    - `prdec` (`fsubs.c`) left out the assembler's trailing space (its `Text` is of len + 1,
      from `numbuf + 10 - len`). That space covers the end of a wider old figure ("20" is
      three pixels wider than "15"). It goes in the game's bitmap only (`TextBlank`): a
      painted space would also clear the start of the next label's painted letters, which
      reach back into it.

    Forty e2e pictures are recorded anew, and no state dump changed. The shop, fight and
    witch pictures lose old digits. The others change only where the Wlth figure's space
    now covers four pixels of the scroll's shading (x 403–406), as the 1987 space does.

## Open questions

- **Was the save problem ever visible?** Yes: in a scratch build, a saved and loaded game came
  back with every stat at 0. It's fixed now.
- **Does the witch really crash a normal run?** Yes: calling `witch_fx` in play stopped the
  game with SIGTRAP. Fixed now, and seen with the witch herself on screen: script 7
  (`tests/e2e/witch.txt`) takes Julian to her and her beam drains him.
- **The 1987 integer size.** I've inferred 32-bit `int` from the assembler's argument offsets.
  The original build files aren't in the repo to confirm it.
- **The lost first character after a forced line break** (item 10): a 1987 bug in `extract`
  that six speeches showed. Paul chose to fix it; fixed.
- **The random-number generator** (the C library's `rand` against the 1987 generator) is a
  question of faithfulness, not quality, and is Paul's to decide.
- **The audio thread's independence** from game logic: shown by `make tsan` (section 5), after
  one fix (`new_wave`, section 4).
- **Play that changed when frames were very slow. Found and fixed** (12 November 2026). Under
  `make tsan` with the painted art (about a frame a second), the regions and witch scripts came
  out with different enemy encounters and different objects scattered in region 2: the random
  numbers had been drawn a different number of times. Nothing in the game reads the clock, and
  slow frames alone (a scratch build sleeping 100 ms a frame) didn't do it. A library injected
  to report every caller of `rand()` from outside the game found libdispatch
  (`__DISPATCH_ROOT_QUEUE_CONTENDED_WAIT__`, on its own threads), 7 times in one painted run
  with Core Audio: `ft_rand` used `rand()`, whose state is the whole process's, so each of those
  took a number from the game, more often the busier the machine. On a slow device the same play
  could have gone differently. `ft_rand` now has its own state (`rand_r`, which gives the same
  sequence as `rand()` from the same seed: checked for ten million values), so every golden
  state is unchanged, and unit test 6 now calls `rand()` between the game's draws: it fails on
  the old `ft_rand`. With the fix, the regions and witch scripts match their golden state under
  `make tsan` with the painted art and Core Audio, the runs that diverged before.
- **Formatting drift**: measured on 14 November 2026 (item 22). Lines that would change, by
  file: `hires.c` 139, `gdriver.c` 80, `tests/course.c` 65, `fmain.c` 59, `fmain2.h` 52,
  `paintmap.c` 41, `testdrive.c` 37, the rest under 35 each; most are declarations that later
  edits left unaligned. Left as it is: `make format-check` only looks at changed lines, so each
  file comes into step where it is next edited. The 31 such lines in the last eight commits (all
  this session's) were put in style.
- **Why `leaks` can't see the old shape sheets.** My explanation (SDL3's table of valid
  objects) is from memory of SDL3, not from its source.

## 7. Would converting to Swift improve it?

Paul asked whether moving the code to Swift would make it better. In short: for the 1987 game
logic, no, not as a way of improving quality; for the platform layer, perhaps, later, and for
other reasons.

### What there is to convert

About 13,560 lines are the original game and its headers (`fmain.c`, `fmain2.c`, `fsubs.c`,
`narr.c`, `fsupp.c`, `gdriver.c`, `hdrive.c`), of which a large share is the 68000 assembler
kept as comments; the C itself is perhaps 9,000 lines. About 4,340 lines are modern
(`hires.c`, `sdlsubs.c`, `paintmap.c`, `xbr.c`, the `amigaos` shim, `makebitmap.c`). The
original is written in a way Swift can't express directly: `main` is a 2,412-line loop with 72
`goto`s in `fmain.c` (Swift has no `goto`), state in about 300 globals, pointer arithmetic into
big work buffers (`map_mem = sector_mem + SECTOR_OFF`, `track[n] = scoremem + sc_load`,
`nextshape`), 16-bit arithmetic that relies on wrapping, and structs written to disk as raw
bytes. There are no unions or packed structs in the game code, which helps a little.

### What Swift would fix

- **Bounds.** The `c_string` overrun (`sdlsubs.c:112`, now fixed) couldn't have happened with Swift strings and
  arrays; the save loader's trusted counts (`anix`, `mapobs[i]`) would trap instead of writing
  past `anim_list` and `ob_table`. A trap is better than silent corruption, but it's still a
  crash in play: the fix (clamp, reject) is the same in either language.
- **The save block.** Swift has no way to write "the 80 bytes after `map_x`", so it would force
  what item 1 does anyway: a named struct, serialised field by field (`Codable` or by hand).
  The language doesn't fix the bug; it removes the trick that caused it.
- **Uninitialised reads, misaligned loads and `char` signedness** disappear: every variable is
  initialised, unaligned reads go through `loadUnaligned` or `Data`, and `Int8`/`UInt8` say
  what they mean.
- **Leaks, partly.** ARC frees Swift objects, but SDL is a C API: an `SDL_Surface *` or
  `SDL_Cursor *` is still a pointer that has to be freed by hand, or wrapped in a class with a
  `deinit`. Both leaks found today are of exactly this kind, so they'd need the same
  discipline. Only with Apple's frameworks (SpriteKit, Metal, `CGImage`) does ARC do it for you.

### What it wouldn't fix, and what it would break

- **Behaviour.** The ground rule is that the 1987 code mustn't change how the game plays. A
  translation is a change to every line of it. Swift traps on integer overflow by default, and
  the original depends on wrapping (`newx`/`newy`'s word adds and `& 0x7fff`, `fsubs.c:1703`,
  the random generator, the colour and timer arithmetic); every such place needs `&+`, `&*` or
  `truncatingIfNeeded`, and each one missed is a crash in play, while each one wrongly chosen is
  a silent change. The 72 `goto`s in `main` would have to become loops or a state machine,
  which is the "split `main`" change section 2 says not to make.
- **Global state** maps badly. Swift globals are lazily initialised, and in Swift 6's language
  mode a mutable global is an error unless marked `nonisolated(unsafe)` or put on an actor. The
  music runs on SDL's audio thread (`gdriver.c:804`) and shares state with the game. The
  practical result would be one large `Game` class holding the 300 globals as properties, with
  every function a method on it: the same design, more verbose, and no safer.
- **Pointer arithmetic** either stays (as `UnsafeMutablePointer`, with all of C's dangers and
  worse ergonomics) or becomes arrays and indices, which is a rewrite of each routine.
- **The raw save format** can't be kept: Swift doesn't promise struct layout, so old saves
  would need a converter. (They can't be trusted now anyway, section 1.)
- **Logic bugs** such as the witch's `ASSERT(0)` are untouched by the language.

### Performance

The per-frame paths are the two 2xBR passes (`xbr2x`, about 645,000 output pixels a frame),
`paintmap_compose` and `hires_draw`. Optimised Swift (`-O`, with `withUnsafeBufferPointer` in
the inner loops) can match C there. With bounds checks, copy-on-write surprises or `Array` of
structs in the inner loop, it is easily two or three times slower; *that's my experience, not a
measurement of this code.* Unoptimised Swift is much slower than `-O0` C, so the habit of a
debug build for everyday play (the Makefile's `-g -O0`) wouldn't carry over. Moving the filter
to a Metal shader would be the real speed-up, and is independent of the language.

### SDL from Swift, or Apple's frameworks

SDL can be called from Swift through a module map, but every call is C in Swift's syntax:
`OpaquePointer`, `UnsafeMutablePointer<SDL_Surface>`, manual frees. Little is gained.
SpriteKit or Metal would be native, ARC-managed and tvOS-ready, but the game draws into 8-bit
indexed bitmaps with palette fades, so a CPU framebuffer uploaded as a texture each frame would
remain (as now). And the original's loop blocks (`getkey`, `Delay`) where SpriteKit wants to
call the game once a frame; either the control flow is inverted (a rewrite of `main`), or the
game runs on its own thread handing frames over, which works but adds threading the game never
had.

### And tvOS

APPLE-TV.md plans to build the existing C and SDL2 for tvOS, and nothing in it needs Swift.
Where Swift would be natural is the thin platform shell it describes: the save store
(`NSUserDefaults`, iCloud key-value), settings, the `GameController` framework if SDL's pad
support falls short, and the background/foreground lifecycle. Those are new, small, and mostly
Apple API calls, which is where Swift is at its best and C is clumsiest. The repo already has
Swift tools (`utility/sprites/*.swift`).

### The options

| Option | Effort | Risk to play | Gain |
| --- | --- | --- | --- |
| A. Keep C, fix it under tests (sections 2–6) | weeks, in small steps | lowest | every finding here fixed; tests that last |
| B. Swift for the platform layer only; the C game linked as is | 2–4 weeks for 4,300 lines | low, if the E2E tests compare | safer modern code; natural tvOS shell |
| C. File by file, Swift and C side by side | months | medium–high | little: Swift code reading C globals as tuples and pointers is the worst of both |
| D. Full rewrite in Swift | months | high | a cleaner codebase that is no longer the 1987 game |

On B: C globals are visible to Swift, but C arrays arrive as tuples (`anim_list[20]` is a
20-element tuple), and C code calling back into Swift needs `@_cdecl` functions, so the
boundary has to be narrow: the game calls `sdl_endframe`, `Text`, the loaders and the key
buffer, and that is the seam to keep.

### Recommendation

Don't convert the game logic. The 1987 code's problems are a handful of specific faults, all
fixable in C in a few lines each under tests, and a translation would risk the one thing that
matters most here, playing exactly like the original, for safety that the tests and sanitisers
already provide. Keep the modern layer in C too while it's changing daily; if Swift comes in,
let it be new code at the platform edge, the tvOS shell and the save and settings store,
calling the C game through the existing seam.

What would have to be true before even option B:

1. The E2E test driver and state-dump goldens of section 4 exist and pass in both art modes, so
   any replacement can be compared frame by frame with the C.
2. The save format is defined by names, not memory layout (done for the variables, item 1;
   the arrays are still raw structs).
3. `make leaks` passes, driven by the test driver through a full route, so the comparison
   starts from a clean baseline.
4. A release (`-O2`) build exists and its frame time is measured, so a Swift replacement can be
   held to the same number.
5. The painted art has settled, so `hires.c` isn't being rewritten under someone's feet.
