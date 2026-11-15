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
//   pad B down | pad B up   a game pad's button B pressed or let go, as an SDL event, so it goes
//                           through sdl_pump and pad.c as a real pad's would. B is SDL's name:
//                           a, b, x, y, back, guide, start, leftstick, rightstick,
//                           leftshoulder, rightshoulder, dpup, dpdown, dpleft, dpright
//   pad attach | detach     a pretend game pad plugged in or pulled out (SDL's virtual joystick),
//                           so the game opens and closes it as a real one's, and on pulling out
//                           lets go of what its buttons held (controller_removed, sdlsubs.c)
//   sdlkey K down|up [ctrl] [alt] [cmd]
//                           a key on the keyboard pressed or let go, as an SDL event, with those
//                           modifiers held: it goes through sdl_pump as a real key's does, to the
//                           port's own keys (F10, F12, `, Cmd+comma, Ctrl+C: port_key and key_down,
//                           sdlsubs.c) or, through its table, into the game's key buffer. K is
//                           SDL's name for the key (SDL_GetKeyFromName): F10, I, `, Escape, ...
//   axis A V                a pad's axis A moved to V, the same way: leftx, lefty, rightx,
//                           righty (-32768 to 32767; y grows downwards), lefttrigger,
//                           righttrigger (0 to 32767)
//   slot N                  a click on menu slot N (0-11): 'a' + N, released on the next frame
//   dump FILE               the saved state as text (dump_state, fmain2.c)
//   shot                    a screenshot, as the ` key takes: logs/fta-screenshot-fNNNNNN.png
//   picture FILE            the picture the game shows, as a 640 x 400 paletted PNG: each
//                           viewport's visible part of its bitmap, at its place, each line
//                           doubled and low-resolution pixels doubled across; the play area's
//                           32 colours are entries 0-31, the text area's 32-63 (write_picture).
//                           It is the 1987 pixels only (no smoothing, no painted overlays).
//                           With it, FILE.sum: one line, the size and a checksum of the colours
//                           and pixels, which tests/e2e.sh compares (a PNG's bytes depend on
//                           its encoder)
//   ground FILE             the painted map as the play area last showed it, as one line in
//                           FILE: its size and a checksum of its pixels, 4x, with the painted
//                           ground and painted tiles and none of the figures drawn over them
//                           (sdl_smoothed). It moves only when the map's painting does
//                           (paintmap.c, kinds.txt, its textures and tiles), not with the painted
//                           figures. With the 1987 art there is none: the run stops (exit 4)
//   art original | painted  the 1987 pixels (painted frames, painted map and smoothing off) or
//                           the painted art
//   heap mark               note how much the heap holds now (all malloc zones' bytes in use)
//   heap check KB           the run stops with exit code 5 if the heap has grown by more than KB
//                           since the mark (tests/leaks-quick.txt: make leaks-quick)
//   give ITEM N             the hero is given N more of ITEM (the menus follow, as when he picks
//                           one up), so a script can reach play that needs a key, a magic item
//                           or the lasso without the walk to find one. ITEM is its number in
//                           inv_list (0 to 30: the weapons, magic, keys, quest items) or its name
//                           there, any case, with _ for spaces (Gold_Key, glass_vial). Only once
//                           play has started: in the opening the run stops with exit code 4
//   gold N                  the hero is given N more gold
//   luck N                  the hero's luck is set to N (0 to 99): at 0 the next death is his
//                           last, and the next brother sets out (fmain.c), without the four
//                           deaths that take a brother's luck from 20 to 0
//   hunger N, fatigue N     the hero's hunger, weariness or vitality is set to N (0 to 999),
//   vitality N              so a script can reach a long day's hunger and sleep without
//                           playing it (each goes up by one every 128 frames, fmain.c)
//   jump DX DY              the hero and the map move DX across and DY down (-9999 to 9999),
//                           as the 1987 Ctrl+arrow cheat moves them 280 or 150 at a time: to
//                           stand by a person or a place exactly. Only once play has started
//   screen HZ               from now on the game is paced as on a screen refreshing HZ times a
//                           second (1 to 500): Delay sleeps and the turns wait, even with FTA_FAST
//                           (sdl_pretend_screen, pace.c)
//   paced FILE              since the screen step: whether the clock kept the turns, and whether
//                           they took at least their time at 60 a second, as one line in FILE
//                           (a slow machine only takes longer, so it doesn't fail on one)
//   port FILE               the port's own settings as lines in FILE: painted art on or off,
//                           smoothing on or off, and how many screenshots the run has saved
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

#include <SDL_image.h>
#include <ctype.h>
#include <malloc/malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern uint32_t frame_counter; /* sdlsubs.c */
extern int      sdl_smooth;    /* sdlsubs.c */
extern const uint32_t * sdl_smoothed(int * w, int * h); /* sdlsubs.c */

/* fmain.c: what the hero carries, his gold, the items' names, and the menus they enable */
extern UBYTE *         stuff;
extern int16_t         wealth;
extern int16_t         luck;
extern int16_t         hunger, fatigue;
extern struct inv_item inv_list[];
void                   set_options(void);
#define GIVE_ITEMS     31 /* inv_list's items, before the gold pieces (GOLDBASE, fmain.c) */

#define MAX_STEPS 1024

enum action
{
    KEY_DOWN, KEY_UP, CTRL_DOWN, CTRL_UP, TAP, SLOT, PAD_DOWN, PAD_UP, AXIS, DUMP, SHOT, PICTURE,
    ART_ORIGINAL, ART_PAINTED, HEAP_MARK, HEAP_CHECK, GIVE_ITEM, GIVE_GOLD, SET_LUCK, SET_STAT, JUMP,
    QUIT,
    GROUND,
    PAD_ATTACH,
    PAD_DETACH,
    SCREEN,
    PACED,
    SDL_KEY_DOWN,
    SDL_KEY_UP,
    PORT
};

static struct step
{
    uint32_t    frame;
    enum action action;
    int         key;   /* a key, a pad's button or axis, a heap limit, an item */
    int         value; /* an axis's value, how many to give, a key's modifiers */
    char        file[128];
} steps[MAX_STEPS];

static int      nsteps, next_step, started, fast;
static uint32_t max_frames;
static int      release_key = -1; /* a tap's or a slot's release, due on the next frame */
static size_t   heap_marked;      /* the heap's bytes in use at the last "heap mark" */

/* the bytes in use in every malloc zone */
static size_t heap_in_use(void)
{
    malloc_statistics_t st;
    malloc_zone_statistics(NULL, &st);
    return st.size_in_use;
}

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

/* an sdlkey step's modifiers (ctrl, alt, cmd) as SDL's KMOD bits, or -1 for a word that isn't one */
static int parse_mods(char (*words)[128], int n)
{
    int mods = 0;
    for (int i = 0; i < n; i++)
    {
        if (!strcmp(words[i], "ctrl"))
            mods |= KMOD_LCTRL;
        else if (!strcmp(words[i], "alt"))
            mods |= KMOD_LALT;
        else if (!strcmp(words[i], "cmd"))
            mods |= KMOD_LGUI;
        else
            return -1;
    }
    return mods;
}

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

/* an item's number in inv_list, from its number or its name (any case, _ for a space); -1 if
   it isn't one */
static int parse_item(const char * s)
{
    if (isdigit((unsigned char)s[0]))
    {
        char * end;
        long   i = strtol(s, &end, 10);
        return *end || i >= GIVE_ITEMS ? -1 : (int)i;
    }
    for (int i = 0; i < GIVE_ITEMS; i++)
    {
        const char * n = inv_list[i].name;
        size_t       j = 0;
        while (n[j] && s[j] && (n[j] == ' ' ? s[j] == '_' : tolower((unsigned char)n[j]) ==
                                                                 tolower((unsigned char)s[j])))
            j++;
        if (!n[j] && !s[j])
            return i;
    }
    return -1;
}

/* a jump's distance: -9999 to 9999, or 10000 (never a jump) if it isn't one */
static int parse_offset(const char * s)
{
    char * end;
    long   n = strtol(s, &end, 10);
    return *s && !*end && n >= -9999 && n <= 9999 ? (int)n : 10000;
}

/* a luck: 0 to 99, or -1 */
static int parse_luck(const char * s)
{
    char * end;
    long   n = strtol(s, &end, 10);
    return isdigit((unsigned char)s[0]) && !*end && n <= 99 ? (int)n : -1;
}

/* a hunger, fatigue or vitality: 0 to 999, or -1 */
static int parse_stat(const char * s)
{
    char * end;
    long   n = strtol(s, &end, 10);
    return isdigit((unsigned char)s[0]) && !*end && n <= 999 ? (int)n : -1;
}

/* the stats a script can set, in SET_STAT's key */
static const char * const stat_names[] = {"hunger", "fatigue", "vitality"};

/* a count for give or gold: 1 to 999 */
static int parse_count(const char * s)
{
    char * end;
    long   n = strtol(s, &end, 10);
    return isdigit((unsigned char)s[0]) && !*end && n >= 1 && n <= 999 ? (int)n : -1;
}

/* false, with the reason in the log, if the line isn't a step */
static int parse_step(char * line, int lineno, struct step * st)
{
    char word[6][128] = {{0}};
    int  n            = sscanf(line,
                               "%u %127s %127s %127s %127s %127s %127s",
                               &st->frame,
                               word[0],
                               word[1],
                               word[2],
                               word[3],
                               word[4],
                               word[5]);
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
    else if (!strcmp(a, "pad") && n == 4 &&
             (st->key = SDL_GameControllerGetButtonFromString(word[1])) !=
                 SDL_CONTROLLER_BUTTON_INVALID &&
             (!strcmp(word[2], "down") || !strcmp(word[2], "up")))
        st->action = !strcmp(word[2], "down") ? PAD_DOWN : PAD_UP;
    else if (!strcmp(a, "pad") && n == 3 &&
             (!strcmp(word[1], "attach") || !strcmp(word[1], "detach")))
        st->action = !strcmp(word[1], "attach") ? PAD_ATTACH : PAD_DETACH;
    else if (!strcmp(a, "screen") && n == 3 && isdigit((unsigned char)word[1][0]) &&
             atoi(word[1]) >= 1 && atoi(word[1]) <= 500)
    {
        st->action = SCREEN;
        st->value  = atoi(word[1]);
    }
    else if (!strcmp(a, "sdlkey") && n >= 4 && n <= 7 &&
             (st->key = SDL_GetKeyFromName(word[1])) != SDLK_UNKNOWN &&
             (!strcmp(word[2], "down") || !strcmp(word[2], "up")) &&
             (st->value = parse_mods(&word[3], n - 4)) >= 0)
        st->action = !strcmp(word[2], "down") ? SDL_KEY_DOWN : SDL_KEY_UP;
    else if (!strcmp(a, "port") && n == 3)
    {
        st->action = PORT;
        snprintf(st->file, sizeof st->file, "%s", word[1]);
    }
    else if (!strcmp(a, "paced") && n == 3)
    {
        st->action = PACED;
        snprintf(st->file, sizeof st->file, "%s", word[1]);
    }
    else if (!strcmp(a, "axis") && n == 4 &&
             (st->key = SDL_GameControllerGetAxisFromString(word[1])) !=
                 SDL_CONTROLLER_AXIS_INVALID &&
             (isdigit((unsigned char)word[2][0]) || word[2][0] == '-'))
    {
        st->action = AXIS;
        st->value  = atoi(word[2]);
    }
    else if (!strcmp(a, "picture") && n == 3)
    {
        st->action = PICTURE;
        snprintf(st->file, sizeof st->file, "%s", word[1]);
    }
    else if (!strcmp(a, "ground") && n == 3)
    {
        st->action = GROUND;
        snprintf(st->file, sizeof st->file, "%s", word[1]);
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
    else if (!strcmp(a, "heap") && n == 3 && !strcmp(word[1], "mark"))
        st->action = HEAP_MARK;
    else if (!strcmp(a, "heap") && n == 4 && !strcmp(word[1], "check") &&
             isdigit((unsigned char)word[2][0]))
    {
        st->action = HEAP_CHECK;
        st->key    = atoi(word[2]);
    }
    else if (!strcmp(a, "give") && n == 4 && (st->key = parse_item(word[1])) >= 0 &&
             (st->value = parse_count(word[2])) > 0)
        st->action = GIVE_ITEM;
    else if (!strcmp(a, "gold") && n == 3 && (st->value = parse_count(word[1])) > 0)
        st->action = GIVE_GOLD;
    else if (!strcmp(a, "luck") && n == 3 && (st->value = parse_luck(word[1])) >= 0)
        st->action = SET_LUCK;
    else if (n == 3 && (st->value = parse_stat(word[1])) >= 0 &&
             (!strcmp(a, "hunger") || !strcmp(a, "fatigue") || !strcmp(a, "vitality")))
    {
        st->key    = a[0] == 'h' ? 0 : a[0] == 'f' ? 1 : 2;
        st->action = SET_STAT;
    }
    else if (!strcmp(a, "jump") && n == 4 && (st->key = parse_offset(word[1])) != 10000 &&
             (st->value = parse_offset(word[2])) != 10000)
        st->action = JUMP;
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

/* The picture the viewports show, as sdl_drawframe lays them out but at the Amiga's own size,
   with its lines doubled so it looks right: 640 x 400, low-resolution viewports doubled
   across. Each viewport's colours go in a block of 32 palette entries of their own (two
   viewports at most, as the game has), so the picture keeps its pixels' colour numbers and
   stays small. */
static int write_picture(const char * file)
{
    enum { W = 640, H = 400, VIEWPORTS = 2 };
    SDL_Surface * pic = SDL_CreateRGBSurfaceWithFormat(0, W, H, 8, SDL_PIXELFORMAT_INDEX8);
    if (!pic)
        return 0;
    SDL_Color colors[VIEWPORTS * NUM_AMIGA_COLORS];
    for (int i = 0; i < VIEWPORTS * NUM_AMIGA_COLORS; i++)
        colors[i] = (SDL_Color){0, 0, 0, 255};
    SDL_FillRect(pic, NULL, 0);

    int vnum = 0;
    for (struct ViewPort * vp = v.ViewPort; vp && vnum < VIEWPORTS; vp = vp->Next, vnum++)
    {
        SDL_Surface * s = vp->RasInfo->BitMap->Surface;
        for (int i = 0; i < NUM_AMIGA_COLORS; i++)
        {
            colors[vnum * NUM_AMIGA_COLORS + i]   = vp->ColorMap->colors[i];
            colors[vnum * NUM_AMIGA_COLORS + i].a = 255;
        }
        if (vp->DHeight <= 0)
            continue;
        /* the visible part, clipped as sdl_drawframe clips it */
        int sx = vp->RasInfo->RxOffset < 0 ? 0 : vp->RasInfo->RxOffset;
        int sy = vp->RasInfo->RyOffset < 0 ? 0 : vp->RasInfo->RyOffset;
        int sw = vp->DWidth, sh = vp->DHeight;
        if (sx + sw > s->w)
            sw = s->w - sx;
        if (sy + sh > s->h)
            sh = s->h - sy;
        int xs = (vp->Modes & HIRES) ? 1 : 2;
        for (int y = 0; y < sh; y++)
        {
            int dy = 2 * (vp->DyOffset + y);
            if (dy < 0 || dy + 1 >= H)
                continue;
            const uint8_t * in  = (const uint8_t *)s->pixels + (sy + y) * s->pitch + sx;
            uint8_t *       out = (uint8_t *)pic->pixels + dy * pic->pitch;
            for (int x = 0; x < sw; x++)
                for (int k = 0; k < xs; k++)
                {
                    int dx = vp->DxOffset * xs + x * xs + k;
                    if (dx >= 0 && dx < W)
                        /* five bitplanes: colours 0-31, as on the Amiga */
                        out[dx] = (uint8_t)(vnum * NUM_AMIGA_COLORS +
                                            (in[x] & (NUM_AMIGA_COLORS - 1)));
                }
            memcpy(out + pic->pitch, out, W);
        }
    }
    SDL_SetPaletteColors(pic->format->palette, colors, 0, VIEWPORTS * NUM_AMIGA_COLORS);
    int ok = IMG_SavePNG(pic, file) == 0;

    /* FNV-1a, 64 bits, over the colours (r, g, b) and then the pixels, row by row */
    uint64_t sum = 0xcbf29ce484222325ull;
    for (int i = 0; i < VIEWPORTS * NUM_AMIGA_COLORS; i++)
    {
        const uint8_t rgb[3] = {colors[i].r, colors[i].g, colors[i].b};
        for (int k = 0; k < 3; k++)
            sum = (sum ^ rgb[k]) * 0x100000001b3ull;
    }
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            sum = (sum ^ ((const uint8_t *)pic->pixels)[y * pic->pitch + x]) * 0x100000001b3ull;
    SDL_FreeSurface(pic);
    char   sum_file[160];
    snprintf(sum_file, sizeof sum_file, "%s.sum", file);
    FILE * f = fopen(sum_file, "w");
    if (!f)
        return 0;
    fprintf(f, "picture %dx%d fnv1a64 %016llx\n", W, H, (unsigned long long)sum);
    return fclose(f) == 0 && ok;
}

/* the painted map as the play area last showed it (the "ground" step): 0 if there is none, the
   1987 art being on, or the file can't be written */
static int write_ground(const char * file)
{
    int              w = 0, h = 0;
    const uint32_t * px = sdl_smoothed(&w, &h);
    if (!px || !paintmap_enabled || !sdl_smooth)
    {
        RUNLOGF("!!! testdrive: ground at frame %u with no painted map to read", frame_counter);
        return 0;
    }
    /* FNV-1a, 64 bits, over each pixel's red, green and blue, row by row */
    uint64_t sum = 0xcbf29ce484222325ull;
    for (int i = 0; i < w * h; i++)
        for (int k = 16; k >= 0; k -= 8)
            sum = (sum ^ ((px[i] >> k) & 0xff)) * 0x100000001b3ull;
    FILE * f = fopen(file, "w");
    if (!f)
        return 0;
    fprintf(f, "ground %dx%d fnv1a64 %016llx\n", w, h, (unsigned long long)sum);
    return fclose(f) == 0;
}

/* a game pad's button (PAD_DOWN, PAD_UP) or stick (AXIS), as an SDL event: it reaches the game
   through sdl_pump and pad.c, as a real pad's does */
static void pad_event(const struct step * st)
{
    SDL_Event e;
    SDL_zero(e);
    if (st->action == AXIS)
    {
        e.type        = SDL_CONTROLLERAXISMOTION;
        e.caxis.axis  = (Uint8)st->key;
        e.caxis.value = (Sint16)(st->value < -32768  ? -32768
                                 : st->value > 32767 ? 32767
                                                     : st->value);
    }
    else
    {
        e.type = st->action == PAD_DOWN ? SDL_CONTROLLERBUTTONDOWN : SDL_CONTROLLERBUTTONUP;
        e.cbutton.button = (Uint8)st->key;
        e.cbutton.state  = st->action == PAD_DOWN ? SDL_PRESSED : SDL_RELEASED;
    }
    SDL_PushEvent(&e);
}

/* a key on the keyboard (SDL_KEY_DOWN, SDL_KEY_UP), as an SDL event: it reaches the game through
   sdl_pump, as a real key's does */
static void sdl_key_event(const struct step * st)
{
    SDL_Event e;
    SDL_zero(e);
    e.type                = st->action == SDL_KEY_DOWN ? SDL_KEYDOWN : SDL_KEYUP;
    e.key.state           = st->action == SDL_KEY_DOWN ? SDL_PRESSED : SDL_RELEASED;
    e.key.keysym.sym      = st->key;
    e.key.keysym.scancode = SDL_GetScancodeFromKey(st->key);
    e.key.keysym.mod      = (Uint16)st->value;
    SDL_PushEvent(&e);
}

/* the port's own settings (PORT): what F10, F12 and ` change */
static int write_port(const char * file)
{
    FILE * f = fopen(file, "w");
    if (!f)
        return 0;
    fprintf(f,
            "painted art: %s\nsmoothing: %s\nscreenshots saved: %d\n",
            hires_enabled ? "on" : "off",
            sdl_smooth ? "on" : "off",
            sdl_screenshots_saved);
    return fclose(f) == 0;
}

/* the pretend pad's device index (pad attach), or -1 */
static int virtual_pad = -1;

/* a pretend pad plugged in or pulled out: SDL sends the game the events a real one's do. Stops
   the run (exit 4) if it can't, or if there is none to pull out */
static void pad_plug(int attach)
{
    if (attach && virtual_pad < 0)
    {
        SDL_VirtualJoystickDesc d;
        SDL_zero(d);
        d.version   = SDL_VIRTUAL_JOYSTICK_DESC_VERSION;
        d.type      = SDL_JOYSTICK_TYPE_GAMECONTROLLER;
        d.naxes     = SDL_CONTROLLER_AXIS_MAX;
        d.nbuttons  = SDL_CONTROLLER_BUTTON_MAX;
        d.name      = "testdrive pad";
        virtual_pad = SDL_JoystickAttachVirtualEx(&d);
        if (virtual_pad >= 0)
            return;
    }
    else if (!attach && virtual_pad >= 0 && SDL_JoystickDetachVirtual(virtual_pad) == 0)
    {
        virtual_pad = -1;
        return;
    }
    RUNLOGF("!!! testdrive: can't %s a pad: %s",
            attach ? "attach" : "detach",
            virtual_pad < 0 && !attach ? "none attached" : SDL_GetError());
    sdl_exit(4);
}

/* where the screen step started the clock */
static uint32_t paced_frame;
static Uint64   paced_ms;

/* the paced step's line: the clock kept the turns, and they took at least their time */
static int write_paced(const char * file)
{
    uint32_t turns = frame_counter - paced_frame;
    double   ms    = (double)(SDL_GetTicks64() - paced_ms);
    int      slow  = turns < 2 || ms >= (turns - 2) * 1000.0 / 60;
    RUNLOGF("*TEST* paced: %u turns in %.0f ms", turns, ms);
    FILE * f = fopen(file, "w");
    if (!f)
        return 0;
    fprintf(f,
            "turns kept by %s, at most 60 a second: %s\n",
            sdl_paced() ? "the clock" : "vsync",
            slow ? "yes" : "no");
    return fclose(f) == 0;
}

/* stops the run (exit 4) when a step that needs a brother in play comes before one has set out */
static void need_play(const char * what)
{
    if (!stuff) /* the opening: no brother has set out yet */
    {
        RUNLOGF("!!! testdrive: %s at frame %u, before play has started", what, frame_counter);
        sdl_exit(4);
    }
}

/* the heap has grown no more than st->key KB since the mark, or the run stops (exit 5) */
static void heap_check(const struct step * st)
{
    long grown = ((long)heap_in_use() - (long)heap_marked) / 1024;
    RUNLOGF("*TEST* heap: grew %ld KB since the mark (limit %d KB)", grown, st->key);
    if (grown > st->key)
    {
        RUNLOGF("!!! testdrive: the heap grew %ld KB, more than %d KB", grown, st->key);
        sdl_exit(5);
    }
}

/* give, gold, luck and the stats: the hero's state changed directly, as a cheat would */
static void set_hero(const struct step * st)
{
    switch (st->action)
    {
        case GIVE_ITEM: {
            need_play("give");
            int now        = stuff[st->key] + st->value;
            stuff[st->key] = (UBYTE)(now > 255 ? 255 : now);
            set_options();
            RUNLOGF("*TEST* gave %d %s: %d now", st->value, inv_list[st->key].name, stuff[st->key]);
            break;
        }
        case GIVE_GOLD: {
            int now = wealth + st->value;
            wealth  = (int16_t)(now > 30000 ? 30000 : now);
            set_options();
            RUNLOGF("*TEST* gave %d gold: %d now", st->value, wealth);
            break;
        }
        case SET_LUCK:
            luck = (int16_t)st->value;
            RUNLOGF("*TEST* luck set to %d", luck);
            break;
        case SET_STAT:
            if (st->key == 0)
                hunger = (int16_t)st->value;
            else if (st->key == 1)
                fatigue = (int16_t)st->value;
            else
                anim_list[0].vitality = (int16_t)st->value;
            RUNLOGF("*TEST* %s set to %d", stat_names[st->key], st->value);
            break;
        default:
            break;
    }
}

/* as the Ctrl+arrow cheat does (fmain.c), by any amount */
static void jump(const struct step * st)
{
    need_play("jump");
    anim_list[0].abs_x += st->key;
    map_x += st->key;
    anim_list[0].abs_y += st->value;
    map_y += st->value;
    RUNLOGF("*TEST* jumped %d, %d: at %d, %d",
            st->key,
            st->value,
            anim_list[0].abs_x,
            anim_list[0].abs_y);
}

/* writes a dump or a picture, or stops the run (exit 4) */
static void write_or_stop(int ok, const char * file)
{
    if (!ok)
    {
        RUNLOGF("!!! testdrive: can't write %s", file);
        sdl_exit(4);
    }
}

static void run_step(const struct step * st)
{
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
        case PAD_DOWN:
        case PAD_UP:
        case AXIS:
            pad_event(st);
            break;
        case PAD_ATTACH:
        case PAD_DETACH:
            pad_plug(st->action == PAD_ATTACH);
            break;
        case SDL_KEY_DOWN:
        case SDL_KEY_UP:
            sdl_key_event(st);
            break;
        case PORT:
            write_or_stop(write_port(st->file), st->file);
            break;
        case SCREEN:
            fast = 0;
            sdl_pretend_screen(st->value);
            paced_frame = frame_counter;
            paced_ms    = SDL_GetTicks64();
            break;
        case PACED:
            write_or_stop(write_paced(st->file), st->file);
            break;
        case DUMP:
            write_or_stop(dump_state(st->file), st->file);
            break;
        case SHOT:
            sdl_screenshot = TRUE;
            break;
        case PICTURE:
            write_or_stop(write_picture(st->file), st->file);
            break;
        case GROUND:
            write_or_stop(write_ground(st->file), st->file);
            break;
        case ART_ORIGINAL:
        case ART_PAINTED:
            hires_enabled = paintmap_enabled = sdl_smooth = st->action == ART_PAINTED;
            break;
        case HEAP_MARK:
            heap_marked = heap_in_use();
            RUNLOGF("*TEST* heap: %zu KB in use", heap_marked / 1024);
            break;
        case HEAP_CHECK:
            heap_check(st);
            break;
        case GIVE_ITEM:
        case GIVE_GOLD:
        case SET_LUCK:
        case SET_STAT:
            set_hero(st);
            break;
        case JUMP:
            jump(st);
            break;
        case QUIT:
            sdl_quit = TRUE;
            break;
    }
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
        run_step(&steps[next_step++]);
        RUNLOGF("*TEST* frame %u: step %d done", frame_counter, next_step);
    }
}
