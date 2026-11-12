// testdrive.c - plays the game from a script, for end-to-end tests (tests/e2e.sh)
//
// Nothing happens unless one of these is set in the environment:
//
//   FTA_SCRIPT=path      run the script: one step per line, "frame action [arguments]",
//                        where frame is the frame_counter value the step waits for; # starts
//                        a comment
//   FTA_FAST=1           Delay doesn't sleep, so the opening's pauses take no time
//   FTA_MAX_FRAMES=n     the watchdog: past frame n the run stops with exit code 3, so a game
//                        stuck in a menu can't hang a test (default 20000 with a script)
//
// Actions:
//
//   key K down | key K up   a key pressed or released, as sdl_pump queues it
//   ctrl down | ctrl up     Ctrl held or let go, for the original's cheat keys (cheat1): with it
//                           held, up, down, right and left jump the hero 150 or 280 pixels
//   tap K                   pressed now, released on the next frame
//   slot N                  a click on menu slot N (0-11): 'a' + N, released on the next frame
//   dump FILE               the saved state as text (dump_state, fmain2.c)
//   shot                    a screenshot, as the ` key takes: logs/fta-screenshot-fNNNNNN.png
//   art original | painted  the 1987 pixels (painted frames, painted map and smoothing off) or
//                           the painted art
//   quit                    the run ends after this frame, with exit code 0
//
// K is the game's key code: a number (24 or 0x18), a character in quotes ('c'), or one of the
// names below (the keypad's directions are kp1 to kp9, as on the Amiga). Each step done is
// written to the log as "*TEST*".

#include "ftale.h"
#include "fmain2.h"
#include "hires.h"
#include "paintmap.h"
#include "testdrive.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern uint32_t frame_counter; /* sdlsubs.c */
extern int      sdl_smooth;    /* sdlsubs.c */

#define MAX_STEPS 1024

enum action { KEY_DOWN, KEY_UP, CTRL_DOWN, CTRL_UP, TAP, SLOT, DUMP, SHOT, ART_ORIGINAL, ART_PAINTED, QUIT };

static struct step
{
    uint32_t    frame;
    enum action action;
    int         key;
    char        file[128];
} steps[MAX_STEPS];

static int      nsteps, next_step, started, fast;
static uint32_t max_frames;
static int      release_key = -1; /* a tap's or a slot's release, due on the next frame */

static const struct
{
    const char * name;
    int          key;
} key_names[] = {
    {"space", ' '}, {"return", '\r'}, {"esc", 0x1b}, {"backspace", '\b'}, {"tab", '\t'},
    {"up", 1},      {"down", 2},      {"right", 3},  {"left", 4},        {"kp7", 20},
    {"kp8", 21},    {"kp9", 22},      {"kp6", 23},   {"kp3", 24},        {"kp2", 25},
    {"kp1", 26},    {"kp4", 27},      {"kp5", 29},   {"f1", 10},         {"f2", 11},
    {"f3", 12},     {"f4", 13},       {"f5", 14},    {"f6", 15},         {"f7", 16},
    {"f8", 17},     {"f9", 18},       {"f10", 19},
};

static int parse_key(const char * s)
{
    if (s[0] == '\'' && s[1] && s[2] == '\'')
        return (unsigned char)s[1];
    if (isdigit((unsigned char)s[0]))
    {
        char * end;
        long   k = strtol(s, &end, 0);
        return *end || k < 0 || k > 0x7f ? -1 : (int)k;
    }
    for (size_t i = 0; i < sizeof key_names / sizeof key_names[0]; i++)
        if (!strcmp(s, key_names[i].name))
            return key_names[i].key;
    return -1;
}

/* false, with the reason in the log, if the line isn't a step */
static int parse_step(char * line, int lineno, struct step * st)
{
    char word[4][128] = {{0}};
    int  n = sscanf(line, "%u %127s %127s %127s", &st->frame, word[0], word[1], word[2]);
    if (n < 2)
    {
        RUNLOGF("!!! testdrive: line %d: expected \"frame action\"", lineno);
        return 0;
    }
    const char * a = word[0];
    if (!strcmp(a, "key") && n == 4 && (st->key = parse_key(word[1])) >= 0 &&
        (!strcmp(word[2], "down") || !strcmp(word[2], "up")))
        st->action = !strcmp(word[2], "down") ? KEY_DOWN : KEY_UP;
    else if (!strcmp(a, "ctrl") && n == 3 && (!strcmp(word[1], "down") || !strcmp(word[1], "up")))
        st->action = !strcmp(word[1], "down") ? CTRL_DOWN : CTRL_UP;
    else if (!strcmp(a, "tap") && n == 3 && (st->key = parse_key(word[1])) >= 0)
        st->action = TAP;
    else if (!strcmp(a, "slot") && n == 3 && isdigit((unsigned char)word[1][0]) &&
             atoi(word[1]) < 12)
    {
        st->action = SLOT;
        st->key    = 'a' + atoi(word[1]);
    }
    else if (!strcmp(a, "dump") && n == 3)
    {
        st->action = DUMP;
        snprintf(st->file, sizeof st->file, "%s", word[1]);
    }
    else if (!strcmp(a, "shot") && n == 2)
        st->action = SHOT;
    else if (!strcmp(a, "art") && n == 3 && !strcmp(word[1], "original"))
        st->action = ART_ORIGINAL;
    else if (!strcmp(a, "art") && n == 3 && !strcmp(word[1], "painted"))
        st->action = ART_PAINTED;
    else if (!strcmp(a, "quit") && n == 2)
        st->action = QUIT;
    else
    {
        RUNLOGF("!!! testdrive: line %d: not a step: %s", lineno, line);
        return 0;
    }
    return 1;
}

static void start(void)
{
    started            = 1;
    const char * f     = getenv("FTA_FAST");
    fast               = f && *f && strcmp(f, "0");
    const char * path  = getenv("FTA_SCRIPT");
    const char * limit = getenv("FTA_MAX_FRAMES");
    if (limit)
        max_frames = (uint32_t)strtoul(limit, NULL, 10);
    if (!path)
        return;
    if (!limit)
        max_frames = 20000;

    FILE * s = fopen(path, "r");
    if (!s)
    {
        RUNLOGF("!!! testdrive: can't read the script %s", path);
        sdl_exit(4);
    }
    char     line[256];
    int      lineno = 0, bad = 0;
    uint32_t last   = 0;
    while (fgets(line, sizeof line, s))
    {
        lineno++;
        char * hash = strchr(line, '#');
        if (hash)
            *hash = '\0';
        char * p = line;
        while (isspace((unsigned char)*p))
            p++;
        if (!*p)
            continue;
        p[strcspn(p, "\r\n")] = '\0';
        if (nsteps == MAX_STEPS)
        {
            RUNLOGF("!!! testdrive: more than %d steps", MAX_STEPS);
            bad = 1;
            break;
        }
        if (!parse_step(p, lineno, &steps[nsteps]))
        {
            bad = 1;
            continue;
        }
        if (steps[nsteps].frame < last)
        {
            RUNLOGF("!!! testdrive: line %d: frame %u comes before frame %u", lineno,
                    steps[nsteps].frame, last);
            bad = 1;
        }
        last = steps[nsteps++].frame;
    }
    fclose(s);
    if (bad)
        sdl_exit(4);
    RUNLOGF("*TEST* script %s: %d steps, fast %s, watchdog at frame %u", path, nsteps,
            fast ? "on" : "off", max_frames);
}

int testdrive_fast(void)
{
    if (!started)
        start();
    return fast;
}

void testdrive_frame(void)
{
    if (!started)
        start();
    if (max_frames && frame_counter > max_frames)
    {
        RUNLOGF("!!! testdrive: the watchdog stopped the run at frame %u", frame_counter);
        sdl_exit(3);
    }
    if (release_key >= 0)
    {
        add_to_keybuf(release_key | IECODE_UP_PREFIX);
        release_key = -1;
    }
    while (next_step < nsteps && steps[next_step].frame <= frame_counter)
    {
        struct step * st = &steps[next_step++];
        switch (st->action)
        {
            case KEY_DOWN:
                add_to_keybuf(st->key);
                break;
            case KEY_UP:
                add_to_keybuf(st->key | IECODE_UP_PREFIX);
                break;
            case CTRL_DOWN:
            case CTRL_UP:
                cheat1 = st->action == CTRL_DOWN;
                break;
            case TAP:
            case SLOT:
                if (release_key >= 0)
                    add_to_keybuf(release_key | IECODE_UP_PREFIX);
                add_to_keybuf(st->key);
                release_key = st->key;
                break;
            case DUMP:
                if (!dump_state(st->file))
                {
                    RUNLOGF("!!! testdrive: can't write %s", st->file);
                    sdl_exit(4);
                }
                break;
            case SHOT:
                sdl_screenshot = TRUE;
                break;
            case ART_ORIGINAL:
            case ART_PAINTED:
                hires_enabled = paintmap_enabled = sdl_smooth = st->action == ART_PAINTED;
                break;
            case QUIT:
                sdl_quit = TRUE;
                break;
        }
        RUNLOGF("*TEST* frame %u: step %d done", frame_counter, next_step);
    }
}
