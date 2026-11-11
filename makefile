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

# the 1987 code stores negative numbers in plain char (an actor's environ, goal, state):
# make char signed everywhere, as on the Amiga and the Mac, not only where the platform does
CFLAGS  = -g -O0 -Wall -Wextra -Werror -fsigned-char $(shell sdl2-config --cflags)
LDFLAGS =  $(shell sdl2-config --libs) -lSDL2_image

INCS = $(wildcard *.h)
SRCS = $(wildcard *.c)
OBJS = $(addsuffix .o,$(basename $(SRCS)))

all: fta

fta: $(OBJS)
	-mkdir -p logs
	$(LD) $(OBJS) $(LDFLAGS) -o $@

$(OBJS): $(INCS)

# the display filter runs every frame, so optimise it even in debug builds
xbr.o paintmap.o: CFLAGS += -O2

debug: all
	-killall -9 fta
	lldb -b -o run ./fta

# check the game gives memory back: about two and a half minutes in a window (tests/leaks.sh)
leaks: fta
	tests/leaks.sh

# unit tests, each tests/<name>.c with its own main: movement (newx and newy against a model of
# the 1987 assembler), input (sdl_pump takes every event waiting) and limits (hires_record logs,
# once, when it drops a record). The game's own objects are linked in one piece with its main
# hidden, so each test can have its own.
TESTDIR = logs/test
TESTS   = movement input limits
test: $(OBJS) $(addprefix tests/,$(addsuffix .c,$(TESTS)))
	mkdir -p $(TESTDIR)
	ld -r -unexported_symbol _main $(OBJS) -o $(TESTDIR)/game.o
	for t in $(TESTS); do \
		$(CC) $(CFLAGS) -I. tests/$$t.c $(TESTDIR)/game.o $(filter-out -lSDL2main,$(LDFLAGS)) \
			-o $(TESTDIR)/$$t || exit 1; \
		$(TESTDIR)/$$t > $(TESTDIR)/$$t.txt || { grep -E "^(FAIL|$$t:)" $(TESTDIR)/$$t.txt; exit 1; }; \
		grep "^$$t:" $(TESTDIR)/$$t.txt; \
	done

clean:
	rm -f $(OBJS) fta

.PHONY: all debug leaks test clean
