// tests/frames.c: the painted frames (hires.c): the table, the lookup and the records.
//
// hires.c reads its table from the painted strips' file names; every strip in assets/hires must
// be in it (a name it can't read, or one with no sheet, is left out and caught here). Every set
// in the table is attached to a stand-in for its sheet, as the game does when it
// loads one, and checked: its frames lie within its sheet (the sheet's frame count is in its
// file name, "..._16x32_x67.png"), no frame is claimed by two sets, its painted strip loads and
// holds count frames of the sheet's shape, stacked, and hires_frame finds every frame in it at
// its row, and none just outside it unless another set has that frame. Then the lookup gives
// nothing with painted frames off, for no sheet or for a sheet with nothing painted. Last, a
// painted record larger than MAX_W x MAX_H, or past MAX_DRAWS on a page, isn't kept: it doesn't
// count as drawn there (hires_overlaps); tests/limits.c checks that each is logged once. Run with
// `make test`.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"
#include "hires.h"
#include "t.h"

#include <SDL_image.h>
#include <dirent.h>
#include <string.h>

#define MAX_SHEETS 64
#define MAX_FRAMES 128

static struct
{
    const char *  file;
    SDL_Surface * sheet;
    int           fw, fh, frames;
    int           owner[MAX_FRAMES]; /* the set that claims each frame, or -1 */
} sheets[MAX_SHEETS];
static int nsheets;

static int sheet_index(const char * file)
{
    for (int i = 0; i < nsheets; i++)
        if (strcmp(sheets[i].file, file) == 0)
            return i;
    if (nsheets >= MAX_SHEETS)
        return -1;
    int i          = nsheets++;
    sheets[i].file = file;
    const char * u = strrchr(file, '_');
    /* "..._<w>x<h>_x<frames>.png": the frame size is the part before the last '_' */
    const char * v = NULL;
    for (const char * p = file; p < u; p++)
        if (*p == '_')
            v = p;
    if (!u || !v || sscanf(v + 1, "%dx%d", &sheets[i].fw, &sheets[i].fh) != 2 ||
        sscanf(u + 1, "x%d", &sheets[i].frames) != 1)
        sheets[i].frames = 0;
    for (int f = 0; f < MAX_FRAMES; f++)
        sheets[i].owner[f] = -1;
    sheets[i].sheet = SDL_CreateRGBSurfaceWithFormat(0, 1, 1, 32, SDL_PIXELFORMAT_ARGB8888);
    return i;
}

/* the game's headers declare main with arguments (fmain.h) */
int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;
    logfilep = tmpfile();
    if (!logfilep)
        return 1;
    hires_enabled = 1;

    /* --- the table: each set's frames on its sheet, claimed once --- */
    const char *sheet_file, *file;
    int         first, count, nsets = 0;
    for (int s = 0; hires_set_info(s, &sheet_file, &first, &count, &file); s++, nsets++)
    {
        int i = sheet_index(sheet_file);
        EXPECT(i >= 0);
        if (i < 0)
            continue;
        if (sheets[i].frames == 0)
            T_FAIL("set %d: no frame size or count in the sheet's name %s", s, sheet_file);
        EXPECT(count > 0);
        if (first < 0 || first + count > sheets[i].frames || first + count > MAX_FRAMES)
            T_FAIL("set %d (%s): frames %d to %d, but %s has %d", s, file, first,
                   first + count - 1, sheet_file, sheets[i].frames);
        else
            for (int f = first; f < first + count; f++)
            {
                if (sheets[i].owner[f] >= 0)
                    T_FAIL("frame %d of %s is in set %d and set %d (%s)", f, sheet_file,
                           sheets[i].owner[f], s, file);
                else
                    sheets[i].owner[f] = s;
            }
    }
    EXPECT(nsets > 100);

    /* every painted strip is in the table: none was left out for its name */
    DIR * dir = opendir("assets/hires");
    EXPECT(dir != NULL);
    for (struct dirent * e; dir && (e = readdir(dir)) != NULL;)
    {
        if (!strstr(e->d_name, "_frames_"))
            continue;
        char path[300];
        snprintf(path, sizeof path, "assets/hires/%s", e->d_name);
        int found = 0;
        for (int s = 0; !found && hires_set_info(s, &sheet_file, &first, &count, &file); s++)
            found = strcmp(file, path) == 0;
        t_checks++;
        if (!found)
            T_FAIL("%s isn't in the table: its name doesn't give its sheet and frames", path);
    }
    if (dir)
        closedir(dir);

    /* attach each sheet once, as the game does when it loads it */
    for (int i = 0; i < nsheets; i++)
        hires_attach(sheets[i].file, sheets[i].sheet);

    /* --- each set: its strip, and the lookup in and just outside its frames --- */
    for (int s = 0; hires_set_info(s, &sheet_file, &first, &count, &file); s++)
    {
        int i = sheet_index(sheet_file);
        if (i < 0 || sheets[i].frames == 0)
            continue;
        int row = -1;
        SDL_Surface * img = hires_frame(sheets[i].sheet, first, &row);
        if (!img)
        {
            T_FAIL("set %d: %s didn't load, or frame %d isn't found", s, file, first);
            continue;
        }
        /* count frames of the sheet's shape, stacked, at one zoom */
        int z = img->w / sheets[i].fw;
        if (z < 1 || img->w != sheets[i].fw * z || img->h != count * sheets[i].fh * z)
            T_FAIL("%s is %d x %d: not %d frames of %d x %d at one zoom", file, img->w, img->h,
                   count, sheets[i].fw, sheets[i].fh);
        for (int f = first; f < first + count; f++)
        {
            if (sheets[i].owner[f] != s)
                continue; /* claimed twice: said above */
            row = -1;
            EXPECT(hires_frame(sheets[i].sheet, f, &row) == img);
            EXPECT_EQ(row, f - first);
        }
        for (int f = first - 1; f <= first + count; f += count + 1)
            if (f >= 0 && f < MAX_FRAMES && sheets[i].owner[f] < 0)
            {
                row = -1;
                if (hires_frame(sheets[i].sheet, f, &row) != NULL)
                    T_FAIL("frame %d of %s, outside set %d, is found", f, sheet_file, s);
                t_checks++;
            }
    }

    /* --- no lookup with painted frames off, for no sheet, or a sheet with nothing painted --- */
    int           row     = -1;
    SDL_Surface * a_sheet = sheets[0].sheet;
    int           a_frame = 0;
    while (a_frame < MAX_FRAMES && sheets[0].owner[a_frame] < 0)
        a_frame++;
    EXPECT(hires_frame(a_sheet, a_frame, &row) != NULL);
    hires_enabled = 0;
    EXPECT(hires_frame(a_sheet, a_frame, &row) == NULL);
    hires_enabled = 1;
    EXPECT(hires_frame(NULL, a_frame, &row) == NULL);
    SDL_Surface * other = SDL_CreateRGBSurfaceWithFormat(0, 1, 1, 32, SDL_PIXELFORMAT_ARGB8888);
    EXPECT(hires_frame(other, a_frame, &row) == NULL);
    SDL_FreeSurface(other);

    /* --- records: too large, or past MAX_DRAWS, aren't kept --- */
    static struct fpage page;
    static uint8_t      visible[65 * 65];
    SDL_Surface *       img = hires_frame(a_sheet, a_frame, &row);
    memset(visible, 1, sizeof visible);
    hires_begin_page(&page);
    hires_record(&page, img, 0, 0, 0, 0, 0, 63, 63, visible); /* 64 x 64: kept */
    EXPECT(hires_overlaps(&page, 10, 10, 11, 11));
    hires_begin_page(&page);
    EXPECT(!hires_overlaps(&page, 10, 10, 11, 11)); /* a new page starts empty */
    hires_record(&page, img, 0, 0, 0, 0, 0, 64, 10, visible); /* 65 wide */
    hires_record(&page, img, 0, 0, 0, 0, 20, 10, 84, visible); /* 65 high */
    EXPECT(!hires_overlaps(&page, 5, 5, 6, 6));
    EXPECT(!hires_overlaps(&page, 5, 50, 6, 51));
    hires_begin_page(&page);
    for (int k = 0; k < 353; k++)
        hires_record(&page, img, 0, 0, 0, 0, k * 10, 1, k * 10 + 1, visible);
    EXPECT(hires_overlaps(&page, 0, 3510, 1, 3511));  /* the 352nd */
    EXPECT(!hires_overlaps(&page, 0, 3520, 1, 3521)); /* the 353rd, past MAX_DRAWS */

    return t_done("frames",
                  "every painted strip in the table, and every set against its sheet and strip; "
                  "the lookup in and out of range; oversized and excess records refused");
}
