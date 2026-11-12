// tests/save.c: a saved game comes back as it was saved (savegame, fmain2.c).
//
// Starts the game headless in a scratch folder (assets/ and game/ linked in), so its save files
// never land in the repo. Sets everything a save holds to a pattern, saves to slot A, sets it
// all to another pattern, loads slot A, and compares the two state dumps (dump_state, the test
// driver's) line by line. Then damaged files: one without the format tag, one cut short, and ones
// whose brother, sheet or region number is out of range must load nothing and leave the game as
// it was; one whose counts are out of range must have them clamped.
// Run with `make test`; `make CONFIG=asan test` also checks no read goes out of bounds.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"

#include <SDL.h>
#include <ftw.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "tests/t.h"

/* the game's globals a save holds that the headers don't declare */
extern struct shape   anim_list[];
extern struct extent  extent_list[];
extern struct object  ob_listg[];
extern struct object *ob_table[10];
extern int16_t        mapobs[10], dstobs[10], glbobs;
extern UBYTE          julstuff[], philstuff[], kevstuff[];
extern int16_t        anix, anix2, mdex, brother;
extern UWORD          region_num;
extern int32_t        sverr;
extern FILE *         svfilep;
extern int            open_all(void);
extern int            sdl_init(void);

/* the missiles' table: its struct is fmain.c's own (two words and five chars, 10 bytes with
   padding); a save holds all six */
extern uint8_t missile_list[];
#define MISSILE_BYTES (6 * 10)

static int16_t start_mapobs[10];

/* the scratch folder, removed at the end: its links are removed, not followed (FTW_PHYS) */
static char dir[1100];

static int remove_one(const char * path, const struct stat * st, int flag, struct FTW * ftw)
{
    (void)st;
    (void)flag;
    (void)ftw;
    return remove(path);
}

static int finish(int result)
{
    if (dir[0] && chdir("/") == 0)
        nftw(dir, remove_one, 16, FTW_DEPTH | FTW_PHYS);
    return result;
}

/* the variables the code after a load depends on keep their values: the sheets to read
   (actor_file, set_file), the brother whose inventory is current, and encounter_type, which a
   load sets to 0 */
static int kept(const char * name)
{
    return !strcmp(name, "actor_file") || !strcmp(name, "set_file") ||
           !strcmp(name, "brother") || !strcmp(name, "encounter_type");
}

static void fill_bytes(void * p, size_t n, unsigned seed)
{
    uint8_t * b = p;
    for (size_t i = 0; i < n; i++)
        b[i] = (uint8_t)(seed * 37u + i * 11u + 5u);
}

/* everything savegame writes, set to a pattern that differs with seed */
static void fill(unsigned seed)
{
    uint8_t *    var;
    int32_t      size;
    const char * name;
    for (int i = 0; saved_misc_var(i, &var, &size, &name); i++)
        if (!kept(name))
            fill_bytes(var, (size_t)size, seed + (unsigned)i);
    anix  = (int16_t)(4 + seed % 5);
    anix2 = (int16_t)(anix - 1);
    mdex  = (int16_t)(seed % 6);
    fill_bytes(anim_list, (size_t)anix * sizeof(struct shape), seed + 100);
    fill_bytes(julstuff, 35, seed + 101);
    fill_bytes(philstuff, 35, seed + 102);
    fill_bytes(kevstuff, 35, seed + 103);
    fill_bytes(missile_list, MISSILE_BYTES, seed + 104);
    fill_bytes(extent_list, 2 * sizeof(struct extent), seed + 105);
    fill_bytes(ob_listg, (size_t)glbobs * sizeof(struct object), seed + 106);
    for (int r = 0; r < 10; r++)
    {
        mapobs[r] = (int16_t)(start_mapobs[r] - (int)((seed + (unsigned)r) % 2));
        if (mapobs[r] < 0)
            mapobs[r] = 0;
        dstobs[r] = (int16_t)((seed + (unsigned)r) % 2);
        fill_bytes(ob_table[r], (size_t)mapobs[r] * sizeof(struct object), seed + 110 + (unsigned)r);
    }
}

static char * slurp(const char * path, long * len)
{
    FILE * f = fopen(path, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    *len = ftell(f);
    rewind(f);
    char * s = malloc((size_t)*len + 1);
    if (s && fread(s, 1, (size_t)*len, f) != (size_t)*len)
        *len = 0;
    if (s)
        s[*len] = 0;
    fclose(f);
    return s;
}

static int spit(const char * path, const char * s, long len)
{
    FILE * f = fopen(path, "wb");
    if (!f)
        return 0;
    int ok = fwrite(s, 1, (size_t)len, f) == (size_t)len;
    fclose(f);
    return ok;
}

/* the two dumps agree, line by line; the first few differences are reported */
static void expect_same_dump(const char * a, const char * b, const char * what)
{
    long   la, lb;
    char * sa = slurp(a, &la);
    char * sb = slurp(b, &lb);
    EXPECT(sa && sb);
    if (!sa || !sb)
        return;
    int    shown = 0, differ = 0;
    char * pa    = sa;
    char * pb    = sb;
    while (*pa || *pb)
    {
        char * ea = strchr(pa, '\n');
        char * eb = strchr(pb, '\n');
        size_t na = ea ? (size_t)(ea - pa) : strlen(pa);
        size_t nb = eb ? (size_t)(eb - pb) : strlen(pb);
        t_checks++;
        if (na != nb || memcmp(pa, pb, na) != 0)
        {
            differ++;
            if (shown++ < 5)
                T_FAIL("%s: saved \"%.*s\", loaded \"%.*s\"", what, (int)na, pa, (int)nb, pb);
        }
        pa += na + (ea != NULL);
        pb += nb + (eb != NULL);
    }
    if (differ > 5)
        printf("  ... %d lines differ in all\n", differ);
    free(sa);
    free(sb);
}

static void save_slot(int slot)
{
    svflag = 1;
    savegame((int16_t)slot);
}

static void load_slot(int slot)
{
    svflag = 0;
    savegame((int16_t)slot);
}

/* where a variable is in the file: save_misc's, by name, after the tag; "region_num" just after
   them, and "anix" (save_anix's three counts) after that */
static long offset_of(const char * want)
{
    uint8_t *    var;
    int32_t      size;
    const char * name;
    long         off = 8;
    for (int i = 0; saved_misc_var(i, &var, &size, &name); i++)
    {
        if (!strcmp(name, want))
            return off;
        off += size;
    }
    return !strcmp(want, "region_num") ? off : off + 2;
}

/* a copy of the good file with one 16-bit value changed loads nothing: the game is as it was */
static void expect_refused(char * good, long len, const char * name, int16_t value, int slot)
{
    char   file[32];
    long   at = offset_of(name);
    int16_t was;
    memcpy(&was, good + at, sizeof was);
    memcpy(good + at, &value, sizeof value);
    snprintf(file, sizeof file, ".faery_tale_%c.save", 'A' + slot);
    EXPECT(spit(file, good, len));
    memcpy(good + at, &was, sizeof was);
    fill(10 + (unsigned)slot);
    EXPECT(dump_state("before.txt"));
    load_slot(slot);
    EXPECT(sverr != 0);
    EXPECT(dump_state("after.txt"));
    char what[64];
    snprintf(what, sizeof what, "a file with %s %d", name, value);
    expect_same_dump("before.txt", "after.txt", what);
}

/* the game's headers declare main with arguments (fmain.h) */
int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;

    /* a scratch folder with the game's files linked in */
    char repo[1024];
    if (!getcwd(repo, sizeof repo))
        return 1;
    const char * tmp = getenv("TMPDIR");
    snprintf(dir, sizeof dir, "%s/fta-save-XXXXXX", tmp && *tmp ? tmp : "/tmp");
    if (!mkdtemp(dir))
    {
        dir[0] = 0;
        return 1;
    }
    char src[1100], dst[1200];
    const char * links[] = {"assets", "game"};
    for (int i = 0; i < 2; i++)
    {
        snprintf(src, sizeof src, "%s/%s", repo, links[i]);
        snprintf(dst, sizeof dst, "%s/%s", dir, links[i]);
        if (symlink(src, dst) != 0)
            return finish(1);
    }
    snprintf(dst, sizeof dst, "%s/logs", dir);
    if (mkdir(dst, 0755) != 0 || chdir(dir) != 0)
        return finish(1);

    SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
    SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    if (sdl_init() != 0 || open_all() != 0)
    {
        printf("save: the game didn't start\n");
        return finish(1);
    }
    /* as main does before play: text goes to the scroll */
    rp             = &rp_text;
    rp_text.BitMap = bm_text;
    SetFont(rp, afont);
    memcpy(start_mapobs, mapobs, sizeof start_mapobs);
    brother = 1; /* as revive sets it: a load reads the current brother's sheet */

    /* 0. save_misc saves the 1987 block's variables, in its order (the round trip below fills
       and compares through the same table, so it can't see one left out) */
    static const char * const block[] = {
        "map_x",          "map_y",        "hero_x",       "hero_y",       "safe_x",
        "safe_y",         "safe_r",       "img_x",        "img_y",        "riding",
        "flying",         "wcarry",       "turtleprox",   "raftprox",     "brave",
        "luck",           "kind",         "wealth",       "hunger",       "fatigue",
        "brother",        "princess",     "hero_sector",  "hero_place",   "daynight",
        "lightlevel",     "actor_file",   "set_file",     "active_carrier", "xtype",
        "leader",         "secret_timer", "light_timer",  "freeze_timer", "cmode",
        "encounter_type", "pad1",         "pad2",         "pad3",         "pad4",
        "pad5",           "pad6",         "pad7",
    };
    int n = 0;
    {
        uint8_t *    var;
        int32_t      size;
        const char * name;
        for (; saved_misc_var(n, &var, &size, &name); n++)
            if (n < (int)(sizeof block / sizeof block[0]) && strcmp(name, block[n]) != 0)
                T_FAIL("saved variable %d is %s, want %s", n, name, block[n]);
    }
    EXPECT_EQ(n, sizeof block / sizeof block[0]);

    /* 1. a round trip */
    fill(1);
    EXPECT(dump_state("saved.txt"));
    save_slot(0);
    EXPECT_EQ(sverr, 0);
    fill(2);
    load_slot(0);
    EXPECT_EQ(sverr, 0);
    EXPECT(dump_state("loaded.txt"));
    expect_same_dump("saved.txt", "loaded.txt", "round trip");

    /* the file the damaged ones are made from */
    long   len;
    char * good = slurp(".faery_tale_A.save", &len);
    EXPECT(good && len > 100);
    if (!good || len <= 100)
        return finish(t_done("save", "the game's save files"));

    /* 2. no format tag: refused, and nothing in the game changes */
    good[0] ^= 0x20;
    EXPECT(spit(".faery_tale_B.save", good, len));
    good[0] ^= 0x20;
    fill(3);
    EXPECT(dump_state("before.txt"));
    load_slot(1);
    EXPECT(sverr != 0);
    EXPECT(dump_state("after.txt"));
    expect_same_dump("before.txt", "after.txt", "a file without the tag");

    /* 3. cut short: refused, and nothing in the game changes (it used to load up to the cut) */
    EXPECT(spit(".faery_tale_C.save", good, len / 2));
    fill(4);
    EXPECT(dump_state("before.txt"));
    load_slot(2);
    EXPECT(sverr != 0);
    EXPECT(dump_state("after.txt"));
    expect_same_dump("before.txt", "after.txt", "a file cut short");

    /* 4. counts out of range: anix 200, anix2 -3, mdex 9 are clamped to 20, 20 and 0, and the
       load goes ahead */
    long    at  = offset_of("anix");
    int16_t bad[3] = {200, -3, 9};
    /* a copy, padded with zeros so that the 20 actors the clamp allows can all be read: a file
       too short for them is refused as cut short (3) */
    long    padded = len + 8192;
    char *  copy   = calloc(1, (size_t)padded);
    EXPECT(copy != NULL);
    if (!copy)
        return finish(t_done("save", "the game's save files"));
    memcpy(copy, good, (size_t)len);
    memcpy(copy + at, bad, sizeof bad);
    EXPECT(spit(".faery_tale_D.save", copy, padded));
    free(copy);
    fill(5);
    load_slot(3);
    EXPECT_EQ(sverr, 0);
    EXPECT_EQ(anix, 20);
    EXPECT_EQ(anix2, 20);
    EXPECT_EQ(mdex, 0);
    for (int r = 0; r < 10; r++)
        EXPECT(mapobs[r] >= 0 && mapobs[r] <= start_mapobs[r] + 40);

    /* 5. numbers that pick files: refused, and nothing changes (brother 0 used to crash) */
    brother = 1;
    expect_refused(good, len, "brother", 0, 4);
    expect_refused(good, len, "brother", 4, 5);
    expect_refused(good, len, "actor_file", 99, 6);
    expect_refused(good, len, "set_file", -1, 7);
    expect_refused(good, len, "region_num", 50, 4);

    free(good);
    return finish(t_done("save", "a round trip; files without the tag, cut short, with bad numbers or counts"));
}
