# vim: set noet ts=8 sw=8
#
# Faery Tale Adventure - Conversion to SDL2 (macOS initially)
# - 2024 Xark (https://XarkLabs.com) - MIT Licensed, see LICENSE
#
# Original Amiga Release: https://github.com/viridia/faery-tale-amiga
# This Fork:              https://github.com/XarkLabs/faery-tale-amiga (branch "macos")
#

# Makefile "best practices" from https://tech.davis-hansson.com/p/make/ (but not all)
SHELL := bash
.SHELLFLAGS := -eu -o pipefail -c
.ONESHELL:
.DELETE_ON_ERROR:

CC=gcc
LD=gcc

# each configuration builds in its own folder, so two builds never write the same object:
#   make           build/debug, linked to ./fta
#   make asan      build/asan, linked to build/asan/fta (address and undefined-behaviour checks)
#   make tsan      build/tsan, linked to build/tsan/fta (data races between threads: the sound)
#   make uninit    build/pattern and build/zero, each with its fta: every local variable starts
#                  as a junk pattern, or as zero, and the E2E scripts must play the same on both
#   make coverage  build/coverage, linked to build/coverage/fta: counts which lines run
CONFIG ?= debug
BUILD   = build/$(CONFIG)

# the 1987 code stores negative numbers in plain char (an actor's environ, goal, state):
# make char signed everywhere, as on the Amiga and the Mac, not only where the platform does
WARN    = -Wall -Wextra -fsigned-char
#   make release   build/release, linked to build/release/fta (optimised, asserts off)
ifeq ($(CONFIG),asan)
SANITIZE = -fsanitize=address,undefined
CFLAGS   = -g -O1 -fno-omit-frame-pointer -Werror $(SANITIZE) $(WARN) $(shell sdl2-config --cflags)
PROG     = $(BUILD)/fta
else ifeq ($(CONFIG),tsan)
SANITIZE = -fsanitize=thread
CFLAGS   = -g -O1 -fno-omit-frame-pointer -Werror $(SANITIZE) $(WARN) $(shell sdl2-config --cflags)
PROG     = $(BUILD)/fta
else ifneq ($(filter pattern zero,$(CONFIG)),)
SANITIZE =
CFLAGS   = -g -O0 -ftrivial-auto-var-init=$(CONFIG) -Werror $(WARN) $(shell sdl2-config --cflags)
PROG     = $(BUILD)/fta
else ifeq ($(CONFIG),coverage)
SANITIZE = -fprofile-instr-generate -fcoverage-mapping
CFLAGS   = -g -O0 -Werror $(SANITIZE) $(WARN) $(shell sdl2-config --cflags)
PROG     = $(BUILD)/fta
else ifeq ($(CONFIG),release)
SANITIZE =
CFLAGS   = -O2 -DNDEBUG -Werror $(WARN) $(shell sdl2-config --cflags)
PROG     = $(BUILD)/fta
else
SANITIZE =
CFLAGS   = -g -O0 -Werror $(WARN) $(shell sdl2-config --cflags)
PROG     = fta
endif
LDFLAGS = $(SANITIZE) $(shell sdl2-config --libs) -lSDL2_image -framework Cocoa

# the C files, and the Objective-C ones for the Mac's own windows (settings.m)
SRCS  = $(wildcard *.c)
MSRCS = $(wildcard *.m)
OBJS  = $(addprefix $(BUILD)/,$(SRCS:.c=.o) $(MSRCS:.m=.o))

all: $(PROG)

$(PROG): $(OBJS)
	-mkdir -p logs
	$(LD) $(OBJS) $(LDFLAGS) -o $@
ifneq ($(filter asan tsan,$(CONFIG)),)
	# with a sanitizer, sdl2-compat can't find SDL3 and puts up a dialog; it looks beside the
	# program
	ln -sf $(shell sdl2-config --prefix)/lib/libSDL3.0.dylib $(BUILD)/libSDL3.dylib
endif

# -MMD -MP: each object's .d lists the headers it includes, so a header change rebuilds only
# the files that use it
$(BUILD)/%.o: %.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD)/%.o: %.m
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -fobjc-arc -MMD -MP -c $< -o $@

-include $(OBJS:.o=.d)

# the Settings window's Keys tab is KEYS.md's tables (settings.m), made into a header here
$(BUILD)/keys_table.h: KEYS.md utility/keys_table.awk
	@mkdir -p $(BUILD)
	awk -f utility/keys_table.awk KEYS.md > $@
$(BUILD)/settings.o: $(BUILD)/keys_table.h
$(BUILD)/settings.o: CFLAGS += -I$(BUILD)

# the display filter runs every frame, so optimise it even in debug builds
$(BUILD)/xbr.o $(BUILD)/paintmap.o: CFLAGS += -O2

# every file of the game, the 1987 ones too, is held to these, which find nothing in it: a float
# cut to a whole number (-Wfloat-conversion) or quietly made a double (-Wdouble-promotion), a
# 64-bit size cut to 32 bits (-Wshorten-64-to-32), arithmetic on void * (a GNU extension,
# -Wpointer-arith), and a cast that needs more alignment than it has (-Wcast-align: a 32-bit
# surface's rows go through pixel_row, hires.h). So a fix to the 1987 code can't bring one in
# unseen (CODE-QUALITY.md, item 33)
SAFE = -Wfloat-conversion -Wdouble-promotion -Wshorten-64-to-32 -Wpointer-arith -Wcast-align
$(OBJS): CFLAGS += $(SAFE)

# the files written for the port, not the 1987 game, are held to more: full prototypes (the 1987
# files declare functions without them); no name that hides another (-Wshadow: the 1987 globals
# have names as short as v, rp and wt, easily hidden by a local by mistake); no comma joining
# statements (-Wcomma); and no function shared without a declaration in a header
# (-Wmissing-prototypes). The 1987 files have 54, 7, 5 and 2 of these, none a bug, and keep them
# (the ground rule: they change only for safety)
MODERN = hires xbr sdlsubs amigaos testdrive settings paintmap pad pace par
STRICT = -Wstrict-prototypes -Wshadow -Wcomma -Wmissing-prototypes
$(addprefix $(BUILD)/,$(addsuffix .o,$(MODERN))): CFLAGS += $(STRICT)

asan:
	$(MAKE) CONFIG=asan

tsan:
	$(MAKE) CONFIG=tsan

# uninitialised local variables: the E2E scripts on a build where each starts as a junk pattern
# and on one where each starts as zero; a script that only matches on one of them (or neither)
# read a variable before setting it. About six minutes. The compiler's -Wuninitialized
# (an error here) finds the plain cases; this finds the ones it can't see.
uninit:
	$(MAKE) CONFIG=pattern
	$(MAKE) CONFIG=zero
	fail=0
	E2E_BIN=build/pattern/fta tests/e2e.sh || fail=1
	E2E_BIN=build/zero/fta tests/e2e.sh || fail=1
	exit $$fail

release:
	$(MAKE) CONFIG=release

# which lines the tests run: the unit tests, the quick leak round and the E2E scripts in both
# art modes on an instrumented build, then a table per file and an HTML page per file with the
# lines never run (tests/coverage.sh; build/coverage/report.txt and build/coverage/html/).
# A report, not a check: nothing fails on a low number. COVERAGE_ART=original skips the
# painted runs, the slow half.
coverage:
	tests/coverage.sh

# the static analyser over every file; it fails only on findings that aren't in
# tests/analyze-baseline.txt (compared without line numbers, so moving code doesn't trip it).
# The full report is in build/analyze/report.txt.
analyze: $(BUILD)/keys_table.h
	mkdir -p build/analyze
	for f in $(SRCS) $(MSRCS); do \
		clang --analyze $(WARN) -fobjc-arc -I$(BUILD) $(shell sdl2-config --cflags) -o /dev/null $$f || exit 1; \
	done 2> build/analyze/report.txt
	{ grep "warning:" build/analyze/report.txt || true; } \
		| sed -E 's/:[0-9]+:[0-9]+: warning:/:/' | LC_ALL=C sort > build/analyze/found.txt
	LC_ALL=C comm -23 build/analyze/found.txt tests/analyze-baseline.txt > build/analyze/new.txt
	if [ -s build/analyze/new.txt ]; then \
		echo "analyze: new findings (see build/analyze/report.txt):"; \
		cat build/analyze/new.txt; exit 1; \
	fi
	echo "analyze: `wc -l < build/analyze/found.txt | tr -d ' '` findings, none new"

# the C lines changed since FORMAT_BASE are in .clang-format's style: by default HEAD, the
# changes not yet committed; FORMAT_BASE=origin/modernization checks the commits not yet pushed.
# Only changed lines are looked at, so untouched 1987 lines are never reformatted. A new file is
# looked at once it is added (git add). To apply the style: git clang-format --force HEAD
# (--force, as it otherwise won't touch files with changes not yet staged). Objective-C
# (settings.m) is left out: .clang-format has no section for it. Skipped outside a git checkout
# (a scratch copy) or without clang-format installed.
FORMAT_BASE ?= HEAD
format-check:
	@if ! git rev-parse --git-dir > /dev/null 2>&1; then \
		echo "format-check: not a git checkout, skipped"; \
	elif ! command -v git-clang-format > /dev/null; then \
		echo "format-check: no clang-format (brew install clang-format), skipped"; \
	else \
		mkdir -p build; \
		git clang-format --diff --extensions c,h $(FORMAT_BASE) > build/format.diff 2>&1; s=$$?; \
		if [ $$s -eq 0 ]; then \
			echo "format-check: the lines changed since $(FORMAT_BASE) are in style"; \
		elif [ $$s -eq 1 ]; then \
			cat build/format.diff; \
			echo "format-check: these changed lines aren't in .clang-format's style"; \
			echo "(git clang-format --force $(FORMAT_BASE) puts them in it)"; \
			exit 1; \
		else \
			cat build/format.diff; \
			echo "format-check: git clang-format failed"; \
			exit $$s; \
		fi; \
	fi

# everything to run before a commit: builds, unit tests, analyser, e2e, the same under ASan
# and on the release build (tests/check.sh, about twelve minutes; tests/check.sh --quick stops
# after the analyser, and make check-full or tests/check.sh --full adds ThreadSanitizer and
# make uninit, about 26 minutes)
check:
	tests/check.sh

check-full:
	tests/check.sh --full

debug: all
	lldb -b -o run ./fta

# check the game gives memory back: about two and a half minutes in a window (tests/leaks.sh)
leaks: fta
	tests/leaks.sh
# the same over hundreds of region crossings, with the painted map (tests/leaks-regions.txt):
# five minutes, sampled late, since some 60 painted sheets load together at the first encounter
leaks-regions: fta
	LEAKS_SCRIPT=tests/leaks-regions.txt LEAKS_FIRST=180 LEAKS_SECOND=300 tests/leaks.sh
# headless, the heap measured by the game itself over a round of saving, dying and reviving,
# loading, region crossings and art switches (tests/leaks-quick.sh: about 70 seconds); make test
# ends with it, except under ASan
leaks-quick: fta
	tests/leaks-quick.sh
# the same round under the leaks tool, which names every block lost by the time the game quits,
# however rarely (tests/leaks-paths.sh: about a minute and a quarter); make check runs it
leaks-paths: fta
	tests/leaks-paths.sh

# play the game from the scripts in tests/e2e/ and compare its state with the recorded state
# (tests/e2e.sh: headless, about two minutes). E2E_BIN=build/asan/fta runs the sanitised game;
# E2E_ART=painted runs with the painted art; tests/e2e.sh --record NAME records a script anew.
e2e: fta
	tests/e2e.sh

# unit tests, each tests/<name>.c with its own main, most with the checks in tests/t.h:
#   movement  newx, newy and wrap against a model of the 1987 assembler
#   input     sdl_pump takes every event waiting
#   limits    hires_record logs, once, when it drops a record
#   scaler    xbr2x: flat stays flat, output size, blended diagonals, a pinned picture
#   endian    the byte swaps both ways, big-endian reads at any alignment
#   keys      the key ring buffer and the menu's 12 click slots
#   cstring   c_string keeps long strings inside its buffer
#   random    the first values of ft_rand, bitrand and rnd, pinned as they are now
#   structs   the sizes and offsets of the structs the save file writes
#   save      a saved game loads back as it was; damaged files are refused or clamped
#   collision the map tiles, terrain and blocking in every region, pinned (tests/golden)
#   text      every message wrapped for each brother, and prdec's numbers, pinned (tests/golden)
#   kinds     the painted map's kinds list: which rule wins, a>b, keep, both limits, kinds.txt
#   frames    every painted frame set against its strip; the lookup; oversized records refused
#   course    set_course in every mode against a model of the 1987 assembler
#   pace      the turns at 60 a second on a pretend screen at 30 to 144 Hz (pace.c)
#   settings  the Settings window, built offscreen: the Keys tab holds every row of KEYS.md's
#             tables, Cmd+W, the menu item (tests/settings.m, Objective-C)
# The game's own objects are linked in one piece with its main hidden, so each test can have
# its own.
TESTDIR = $(BUILD)/test
TESTS   = movement input limits scaler endian keys cstring random structs save collision text kinds frames course pace settings
TSRCS   = $(foreach t,$(TESTS),$(wildcard tests/$(t).c tests/$(t).m))
test: $(OBJS) $(TSRCS) tests/t.h tests/headless.h tests/golden.h
	mkdir -p $(TESTDIR)
ifeq ($(CONFIG),asan)
	ln -sf $(shell sdl2-config --prefix)/lib/libSDL3.0.dylib $(TESTDIR)/libSDL3.dylib
endif
	ld -r -unexported_symbol _main $(OBJS) -o $(TESTDIR)/game.o
	for t in $(TESTS); do \
		src=tests/$$t.c; objc=; \
		[ -f $$src ] || { src=tests/$$t.m; objc=-fobjc-arc; }; \
		$(CC) $(CFLAGS) $$objc -I. $$src $(TESTDIR)/game.o $(filter-out -lSDL2main,$(LDFLAGS)) \
			-o $(TESTDIR)/$$t || exit 1; \
		$(TESTDIR)/$$t > $(TESTDIR)/$$t.txt || { grep -E "^(FAIL|$$t:)" $(TESTDIR)/$$t.txt; exit 1; }; \
		grep "^$$t:" $(TESTDIR)/$$t.txt; \
	done
ifeq ($(filter asan coverage,$(CONFIG)),)
	$(MAKE) leaks-quick
endif

clean:
	rm -rf build
	rm -f fta

.PHONY: all asan tsan uninit release coverage analyze format-check check check-full debug leaks leaks-regions leaks-quick leaks-paths e2e test clean
