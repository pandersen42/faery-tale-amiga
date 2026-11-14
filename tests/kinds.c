// tests/kinds.c: the painted map's kinds list (paintmap.c), read by paintmap_load_kinds.
//
// A small list fed from memory checks the rules: a rule for every set, for one set, for some
// tiles of one set, and for some rows of a tile ("@rows"), the most particular winning; "a>b" and
// "a^b" kinds and their bases; "keep"; comments, short lines and tiles past 63 skipped. Then the limits: past MAX_KINDS (64) kinds a
// kind's rules are left out and it is said once in the run log, and past MAX_RULES (320) lines the rest
// are. Last, the real assets/hires/map/kinds.txt is read whole, with room to spare under both
// limits. Run with `make test`.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"
#include "paintmap.h"
#include "t.h"

#include <string.h>

static int load_text(const char * text)
{
    FILE * f = fmemopen((void *)text, strlen(text), "r");
    if (!f)
        return -1;
    int n = paintmap_load_kinds(f);
    fclose(f);
    return n;
}

static int kind(const char * name)
{
    for (int k = 0; k < paintmap_kind_count(); k++)
        if (strcmp(paintmap_kind_name(k), name) == 0)
            return k;
    return -2; /* not -1, which paintmap_rule_kind gives for no rule */
}

static int count_lines(FILE * f, const char * text)
{
    char line[512];
    int  n = 0;
    rewind(f);
    while (fgets(line, sizeof line, f))
        if (strstr(line, text))
            n++;
    return n;
}

/* the game's headers declare main with arguments (fmain.h) */
int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;
    logfilep = tmpfile();
    if (!logfilep)
        return 1;

    /* --- the rules --- */
    EXPECT_EQ(load_text("# a comment\n"
                        "0 007700 grass\n"
                        "too short\n"
                        "360 007700 moss\n"
                        "360:3,5-7 007700 sand\n"
                        "360:63,64-70 007700 stone\n"
                        "280 004400 shadow>grass\n"
                        "280 222233 bricks>slabs\n"
                        "200 222233 rockshade^rock\n"
                        "240:28 ddbb88 keep\n"),
              8);
    EXPECT_EQ(paintmap_kind_count(), 10); /* grass moss sand stone shadow>grass bricks>slabs slabs
                                             rockshade^rock rock keep */

    /* every set, every tile */
    EXPECT_EQ(paintmap_rule_kind(320, 0, 0x007700), kind("grass"));
    EXPECT_EQ(paintmap_rule_kind(280, 63, 0x007700), kind("grass"));
    /* one set beats every set; some tiles of it beat that */
    EXPECT_EQ(paintmap_rule_kind(360, 0, 0x007700), kind("moss"));
    EXPECT_EQ(paintmap_rule_kind(360, 3, 0x007700), kind("sand"));
    EXPECT_EQ(paintmap_rule_kind(360, 4, 0x007700), kind("moss"));
    EXPECT_EQ(paintmap_rule_kind(360, 5, 0x007700), kind("sand"));
    EXPECT_EQ(paintmap_rule_kind(360, 7, 0x007700), kind("sand"));
    EXPECT_EQ(paintmap_rule_kind(360, 8, 0x007700), kind("moss"));
    /* tile 63 is the last; 64 and on are past a set's tiles and left out */
    EXPECT_EQ(paintmap_rule_kind(360, 63, 0x007700), kind("stone"));
    EXPECT_EQ(paintmap_rule_kind(360, 62, 0x007700), kind("moss"));
    /* another colour, or a set with no rule for it, has no kind */
    EXPECT_EQ(paintmap_rule_kind(360, 0, 0x007701), -1);
    EXPECT_EQ(paintmap_rule_kind(320, 0, 0x004400), -1);
    /* "a>b": a kind of its own, on b's texture; b is added if it isn't there */
    EXPECT_EQ(paintmap_rule_kind(280, 0, 0x004400), kind("shadow>grass"));
    EXPECT_EQ(paintmap_kind_base(kind("shadow>grass")), kind("grass"));
    EXPECT_EQ(paintmap_kind_base(kind("bricks>slabs")), kind("slabs"));
    EXPECT_EQ(paintmap_kind_base(kind("slabs")), kind("slabs"));
    EXPECT_EQ(paintmap_kind_base(kind("grass")), kind("grass"));
    /* "a^b": the game's own pixels with b's grain; b is its base too, and only it is a grain kind */
    EXPECT_EQ(paintmap_rule_kind(200, 0, 0x222233), kind("rockshade^rock"));
    EXPECT_EQ(paintmap_kind_base(kind("rockshade^rock")), kind("rock"));
    EXPECT(paintmap_kind_grain(kind("rockshade^rock")));
    EXPECT(!paintmap_kind_grain(kind("rock")));
    EXPECT(!paintmap_kind_grain(kind("shadow>grass")));
    /* "keep" is a kind like any other here (kind_of keeps the pixel) */
    EXPECT_EQ(paintmap_rule_kind(240, 28, 0xddbb88), kind("keep"));
    EXPECT_EQ(paintmap_rule_kind(240, 29, 0xddbb88), -1);
    /* the order of the lines doesn't matter: particular first, general after */
    EXPECT_EQ(load_text("320:9 0000ff sea\n"
                        "320 0000ff lake\n"
                        "0 0000ff water\n"),
              3);
    EXPECT_EQ(paintmap_rule_kind(320, 9, 0x0000ff), kind("sea"));
    EXPECT_EQ(paintmap_rule_kind(320, 8, 0x0000ff), kind("lake"));
    EXPECT_EQ(paintmap_rule_kind(440, 9, 0x0000ff), kind("water"));
    /* "@rows": a rule for some rows of a tile's 32, more particular than the tile without them */
    EXPECT_EQ(load_text("680:56 994411 planks\n"
                        "680:56@8-14 994411 countertop\n"
                        "680:57@0,31 994411 rim\n"),
              3);
    EXPECT_EQ(paintmap_rule_kind_row(680, 56, 8, 0x994411), kind("countertop"));
    EXPECT_EQ(paintmap_rule_kind_row(680, 56, 14, 0x994411), kind("countertop"));
    EXPECT_EQ(paintmap_rule_kind_row(680, 56, 15, 0x994411), kind("planks"));
    EXPECT_EQ(paintmap_rule_kind_row(680, 56, 7, 0x994411), kind("planks"));
    EXPECT_EQ(paintmap_rule_kind(680, 56, 0x994411), kind("planks")); /* row 0 */
    EXPECT_EQ(paintmap_rule_kind_row(680, 57, 31, 0x994411), kind("rim"));
    EXPECT_EQ(paintmap_rule_kind_row(680, 57, 1, 0x994411), -1);
    /* reading again starts afresh */
    EXPECT_EQ(load_text("0 112233 dirt\n"), 1);
    EXPECT_EQ(paintmap_kind_count(), 1);
    EXPECT_EQ(paintmap_rule_kind(360, 3, 0x007700), -1);

    /* --- MAX_KINDS: 66 kinds, the last two left out, said once --- */
    static char text[64 * 400];
    char *      p = text;
    for (int i = 0; i < 66; i++)
        p += snprintf(p, (size_t)(text + sizeof text - p), "0 %06x kind%d\n", i, i);
    EXPECT_EQ(load_text(text), 64);
    EXPECT_EQ(paintmap_kind_count(), 64);
    EXPECT_EQ(paintmap_rule_kind(0, 0, 63), kind("kind63"));
    EXPECT_EQ(paintmap_rule_kind(0, 0, 64), -1);
    EXPECT_EQ(paintmap_rule_kind(0, 0, 65), -1);
    /* read again: the same, and not said again */
    EXPECT_EQ(load_text(text), 64);
    fflush(logfilep);
    EXPECT_EQ(count_lines(logfilep, "more than MAX_KINDS"), 1);

    /* --- MAX_RULES: 360 lines, 320 kept, the first left out said --- */
    p = text;
    for (int i = 0; i < 360; i++)
        p += snprintf(p, (size_t)(text + sizeof text - p), "%d 007700 grass\n", 100 + i);
    EXPECT_EQ(load_text(text), 320);
    EXPECT_EQ(paintmap_rule_kind(419, 0, 0x007700), kind("grass"));
    EXPECT_EQ(paintmap_rule_kind(420, 0, 0x007700), -1);
    fflush(logfilep);
    EXPECT_EQ(count_lines(logfilep, "more than MAX_RULES"), 1);

    /* --- the real list: read whole, with room under both limits --- */
    FILE * f = fopen("assets/hires/map/kinds.txt", "r");
    EXPECT(f != NULL);
    if (f)
    {
        int lines = 0;
        char line[256], a[64], b[16], c[32];
        while (fgets(line, sizeof line, f))
            if (line[0] != '#' && sscanf(line, "%63s %15s %31s", a, b, c) == 3)
                lines++;
        rewind(f);
        int rules = paintmap_load_kinds(f);
        fclose(f);
        EXPECT_EQ(rules, lines);
        EXPECT(rules < 320);
        EXPECT(paintmap_kind_count() < 64);
        EXPECT(kind("grass") >= 0);
        EXPECT_EQ(paintmap_rule_kind(1, 0, 0x007700), kind("grass"));
    }

    return t_done("kinds",
                  "rules for every set, one set, some tiles and rows; a>b; a^b; keep; both limits; "
                  "the real kinds.txt");
}
