// tests/collision.c: where the map blocks a figure, pinned as it is now (characterisation).
//
// Loads every region headless and records what the 1987 lookups answer: the tile at each map
// square (mapxy), the terrain at every 8x8 block (px_to_im), the blocking test at a figure's
// feet (prox), past the region's edges too, and the figure-against-figure test (proxcheck) and
// distance (calc_dist) round a few placed figures. Each region's answers go in one line of
// counts and hashes, compared with tests/golden/collision.txt; a difference means the map data
// or the lookups changed. Set FTA_RECORD=1 to write the file afresh after a change that is
// meant (and say why in the commit).
// Run with `make test`; `make CONFIG=asan test` also checks no read goes out of bounds.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tests/headless.h"
#include "tests/t.h"

extern UBYTE   julstuff[], *stuff;
extern int16_t brother;
extern UWORD   region_num;
extern int     fta_log_level;
extern int32_t px_to_im(USHORT x, USHORT y);
extern int32_t prox(int32_t x, int32_t y);
extern UBYTE * mapxy(int32_t x, int32_t y);
extern int     proxcheck(int x, int y, int i);
extern int     calc_dist(int32_t a, int32_t b);

#define STATBASE 25 /* fmain.c's: the statues found, which open Azal in region 4 */

/* FNV-1a over 32-bit values */
static uint32_t hash_add(uint32_t h, int32_t v)
{
    for (int i = 0; i < 4; i++)
    {
        h ^= (uint8_t)(v >> (8 * i));
        h *= 16777619u;
    }
    return h;
}
#define HASH_START 2166136261u

/* the lines this run gives, compared with (or written to) the golden file */
static char   out[64][400];
static int    lines;
static void   say(const char * fmt, ...) __attribute__((format(printf, 1, 2)));
static void   say(const char * fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    if (lines < 64)
        vsnprintf(out[lines++], sizeof out[0], fmt, ap);
    va_end(ap);
}

/* loads region r as the game does when the hero crosses into it, and places it as gen_mini does */
static void enter_region(int r)
{
    new_region = r;
    load_all();
    int xr = r > 7 ? 0 : r & 1, yr = r >> 1;
    xreg   = xr << 6;
    yreg   = yr << 5;
}

/* one region's answers: label, then tiles, terrain, prox and edges */
static void record_region(const char * label, int r)
{
    EXPECT_EQ(region_num, r);
    int32_t xbase = (r > 7 ? 0 : r & 1) * 16384, ybase = (r >> 1) * 8192;

    /* every map square: 1024 across, 256 down */
    uint32_t th = HASH_START;
    int      seen[256] = {0}, kinds = 0;
    for (int32_t ty = 0; ty < 256; ty++)
        for (int32_t tx = 0; tx < 1024; tx++)
        {
            UBYTE t = *mapxy(xbase / 16 + tx, ybase / 32 + ty);
            th      = hash_add(th, t);
            if (!seen[t]++)
                kinds++;
        }

    /* every 8x8 block, where px_to_im's answer is the same throughout */
    uint32_t ih = HASH_START;
    long     count[16] = {0};
    for (int32_t y = ybase + 5; y < ybase + 8192; y += 8)
        for (int32_t x = xbase + 3; x < xbase + 16384; x += 8)
        {
            int32_t v = px_to_im((USHORT)x, (USHORT)y);
            ih        = hash_add(ih, v);
            count[v & 15]++;
        }

    /* prox at two offsets within the block, so its two points fall in the same and in
       different blocks */
    uint32_t ph = HASH_START;
    long     blocked = 0;
    for (int32_t y = ybase; y < ybase + 8192; y += 8)
        for (int32_t x = xbase; x < xbase + 16384; x += 8)
        {
            int32_t a = prox(x + 2, y + 1), b = prox(x + 6, y + 7);
            ph        = hash_add(hash_add(ph, a), b);
            blocked += (a != 0) + (b != 0);
        }

    /* past the edges: rows above and below the region (px_to_im holds the row in it) and a row
       across the whole world (the column wraps) */
    uint32_t eh = HASH_START;
    for (int32_t x = 3; x < 65536; x += 8)
    {
        eh = hash_add(eh, px_to_im((USHORT)x, (USHORT)(ybase - 43)));
        eh = hash_add(eh, px_to_im((USHORT)x, (USHORT)(ybase + 8192 + 45)));
        eh = hash_add(eh, px_to_im((USHORT)x, (USHORT)(ybase + 1005)));
        eh = hash_add(eh, *mapxy(x / 16, ybase / 32 + 100));
    }

    char hist[200] = "", *p = hist;
    for (int v = 0; v < 16; v++)
        if (count[v])
            p += snprintf(p, sizeof hist - (size_t)(p - hist), " %d:%ld", v, count[v]);
    say("%s: tiles %08x (%d kinds) terrain %08x (%s ) prox %08x (%ld blocked) edges %08x",
        label, th, kinds, ih, hist, ph, blocked, eh);
}

/* a figure in anim_list */
static void place(int i, int type, int race, int state, int x, int y)
{
    memset(&anim_list[i], 0, sizeof anim_list[i]);
    anim_list[i].type  = (char)type;
    anim_list[i].race  = (UBYTE)race;
    anim_list[i].state = (char)state;
    anim_list[i].abs_x = (uint16_t)x;
    anim_list[i].abs_y = (uint16_t)y;
}

/* the hero, an enemy and a wraith over the ground round (cx, cy), with no figures in the way:
   the enemy is blocked where prox says, the hero passes types 8 and 9 too, a wraith passes all */
static void terrain_sweep(const char * label, int cx, int cy)
{
    anix = 0;
    place(1, ENEMY, 0, 0, 0, 0);
    place(2, ENEMY, 2, 0, 0, 0);
    uint32_t h = HASH_START;
    long     hero = 0, enemy = 0, wraith = 0, wall = 0, eight = 0;
    for (int y = cy - 400; y < cy + 400; y += 3)
        for (int x = cx - 600; x < cx + 600; x += 3)
        {
            int t = prox(x, y), a = proxcheck(x, y, 0), b = proxcheck(x, y, 1),
                c = proxcheck(x, y, 2);
            h = hash_add(hash_add(hash_add(h, a), b), c);
            hero += a != 0;
            enemy += b != 0;
            wraith += c != 0;
            wall += t == 1;
            eight += t == 8 || t == 9;
            EXPECT_EQ(b, t);
            EXPECT_EQ(a, t == 8 || t == 9 ? 0 : t);
            EXPECT_EQ(c, 0);
        }
    say("%s: %08x (blocked: hero %ld, enemy %ld, wraith %ld; walls %ld, types 8 and 9 %ld)", label,
        h, hero, enemy, wraith, wall, eight);
}

/* figures against figures, and against terrain, in region 3 round Tambry */
static void record_figures(void)
{
    enter_region(3);
    const int ax = 19099, ay = 15755; /* open ground by Tambry */
    EXPECT_EQ(prox(ax, ay), 0);

    /* a figure blocks another within 10 across and 8 down, whatever its direction */
    anix = 3;
    place(0, PHIL, 0, 0, ax, ay);
    place(1, ENEMY, 0, 0, ax, ay); /* 1 is never in the way (the raft or the hero's mount) */
    place(2, ENEMY, 0, 0, ax + 40, ay);
    EXPECT_EQ(proxcheck(ax, ay, 0), 0);
    EXPECT_EQ(proxcheck(ax + 30, ay, 0), 16);
    EXPECT_EQ(proxcheck(ax + 29, ay, 0), 0);
    EXPECT_EQ(proxcheck(ax + 50, ay, 0), 16);
    EXPECT_EQ(proxcheck(ax + 51, ay, 0), 0);
    EXPECT_EQ(proxcheck(ax + 40, ay + 8, 0), 16);
    EXPECT_EQ(proxcheck(ax + 40, ay + 9, 0), 0);
    EXPECT_EQ(proxcheck(ax + 40, ay - 8, 0), 16);
    EXPECT_EQ(proxcheck(ax + 40, ay - 9, 0), 0);
    EXPECT_EQ(proxcheck(ax + 40, ay, 2), 0); /* not in its own way */
    EXPECT_EQ(proxcheck(ax, ay, 2), 16);     /* the hero is in the enemy's */
    anim_list[2].state = DEAD;
    EXPECT_EQ(proxcheck(ax + 40, ay, 0), 0); /* the dead are walked over */
    anim_list[2].state = 0;
    anim_list[2].type  = CARRIER;
    EXPECT_EQ(proxcheck(ax + 40, ay, 0), 0); /* and carriers */
    anim_list[2].type = ENEMY;
    anix              = 2;
    EXPECT_EQ(proxcheck(ax + 40, ay, 0), 0); /* only the first anix figures count */

    terrain_sweep("figures by Tambry", ax, ay);

    /* indoors, round the first place where prox gives type 8 or 9, which only the hero passes */
    enter_region(8);
    int fx = 0, fy = 0;
    for (int y = 32768 + 5; !fx && y < 32768 + 8192; y += 8)
        for (int x = 3; !fx && x < 16384; x += 8)
            if (prox(x, y) == 8 || prox(x, y) == 9)
                fx = x, fy = y;
    EXPECT(fx != 0);
    terrain_sweep("figures indoors", fx, fy);

    /* distance: the larger, unless the two are within double, then 5/7 of the sum */
    anix = 2;
    place(0, PHIL, 0, 0, 1000, 1000);
    struct
    {
        int dx, dy, want;
    } d[] = {{0, 0, 0}, {10, 0, 10}, {-21, 0, 21}, {10, 5, 10}, {11, 5, 11}, {3, 4, 5},
             {7, 7, 10}, {0, -9, 9}, {5, 10, 10}, {5, 11, 11}, {-100, 60, 114}};
    for (size_t k = 0; k < sizeof d / sizeof d[0]; k++)
    {
        place(1, ENEMY, 0, 0, 1000 + d[k].dx, 1000 + d[k].dy);
        EXPECT_EQ(calc_dist(1, 0), d[k].want);
        EXPECT_EQ(calc_dist(0, 1), d[k].want);
    }
    uint32_t h = HASH_START;
    for (int dy = -300; dy <= 300; dy += 3)
        for (int dx = -300; dx <= 300; dx += 3)
        {
            place(1, ENEMY, 0, 0, 1000 + dx, 1000 + dy);
            h = hash_add(h, calc_dist(1, 0));
        }
    say("distance: %08x", h);
}

/* the game's headers declare main with arguments (fmain.h) */
int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;

    if (headless_start("collision") != 0)
        return headless_finish(1);
    fta_log_level = 0; /* millions of lookups: none of them logged */
    brother       = 1;
    stuff         = julstuff;

    char label[32];
    for (int r = 0; r < NO_REGION; r++)
    {
        snprintf(label, sizeof label, "region %d", r);
        enter_region(r);
        record_region(label, r);
    }
    stuff[STATBASE] = 5; /* with the statues, Azal's gates show in region 4 */
    enter_region(4);
    record_region("region 4 with the statues", 4);
    stuff[STATBASE] = 0;
    record_figures();

    char golden[1200];
    snprintf(golden, sizeof golden, "%s/tests/golden/collision.txt", headless_repo);
    const char * record = getenv("FTA_RECORD");
    if (record && *record)
    {
        FILE * f = fopen(golden, "w");
        if (!f)
            return headless_finish(1);
        for (int i = 0; i < lines; i++)
            fprintf(f, "%s\n", out[i]);
        fclose(f);
        printf("collision: wrote %s\n", golden);
    }
    else
    {
        FILE * f = fopen(golden, "r");
        EXPECT(f != NULL);
        char want[400];
        int  i = 0;
        while (f && fgets(want, sizeof want, f))
        {
            want[strcspn(want, "\n")] = 0;
            t_checks++;
            if (i >= lines)
                T_FAIL("missing: %s", want);
            else if (strcmp(want, out[i]))
                T_FAIL("was  %s\n     now  %s", want, out[i]);
            i++;
        }
        if (f)
            fclose(f);
        for (; i < lines; i++)
            T_FAIL("new: %s", out[i]);
    }
    return headless_finish(
        t_done("collision", "tiles, terrain and blocking in every region; figures; distance"));
}
