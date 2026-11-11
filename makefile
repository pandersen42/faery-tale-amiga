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

clean:
	rm -f $(OBJS) fta

.PHONY: all debug leaks clean
