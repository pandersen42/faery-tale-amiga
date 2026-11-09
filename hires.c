// hires.c - high-resolution replacements for sprite frames (see hires.h)

#include "hires.h"

#include "ftale.h"

#include <SDL_image.h>
#include <string.h>

int hires_enabled = 1;

/* painted frames: which sheet, which of its frames, and the painted strip,
   its frames stacked top to bottom at a whole multiple of the sheet's size */
static struct
{
    const char *  sheet_file;
    int           first, count;
    const char *  file;
    SDL_Surface * sheet; /* the loaded sheet it replaces frames of */
    SDL_Surface * img;
} sets[] = {
    {"assets/shape_0_Julian_16x32_x67.png", 0, 8, "assets/hires/shape_0_Julian_frames_0-7.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 8, 8, "assets/hires/shape_0_Julian_frames_8-15.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 16, 8, "assets/hires/shape_0_Julian_frames_16-23.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 24, 8, "assets/hires/shape_0_Julian_frames_24-31.png",
     NULL, NULL},
};
#define NUM_SETS ((int)(sizeof(sets) / sizeof(sets[0])))

#define MAX_DRAWS 32
#define MAX_W     64
#define MAX_H     64

struct draw
{
    SDL_Surface * img; /* NULL: an ordinary sprite, its palette indices in visible */
    int           row;
    int           fx, fy, x0, y0, x1, y1;
    uint8_t       visible[MAX_H][MAX_W];
};

/* what each of the two pages had drawn on it */
static struct
{
    struct fpage * page;
    int            count;
    struct draw    draws[MAX_DRAWS];
} pages[2];

static int page_index(struct fpage * page)
{
    for (int i = 0; i < 2; i++)
        if (pages[i].page == page)
            return i;
    for (int i = 0; i < 2; i++)
        if (!pages[i].page)
        {
            pages[i].page = page;
            return i;
        }
    return -1;
}

void hires_attach(const char * png_name, SDL_Surface * sheet)
{
    for (int i = 0; i < NUM_SETS; i++)
    {
        if (strcmp(sets[i].sheet_file, png_name) != 0)
            continue;
        sets[i].sheet = sheet;
        if (!sets[i].img)
        {
            SDL_Surface * raw = IMG_Load(sets[i].file);
            if (raw)
            {
                sets[i].img = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_ARGB8888, 0);
                SDL_FreeSurface(raw);
            }
            RUNLOGF("... painted frames %s: %s", sets[i].file, sets[i].img ? "loaded" : IMG_GetError());
        }
    }
}

SDL_Surface * hires_frame(SDL_Surface * sheet, int frame, int * row)
{
    if (!hires_enabled || !sheet)
        return NULL;
    for (int i = 0; i < NUM_SETS; i++)
        if (sets[i].sheet == sheet && sets[i].img && frame >= sets[i].first &&
            frame < sets[i].first + sets[i].count)
        {
            *row = frame - sets[i].first;
            return sets[i].img;
        }
    return NULL;
}

void hires_begin_page(struct fpage * page)
{
    int i = page_index(page);
    if (i >= 0)
        pages[i].count = 0;
}

void hires_record(struct fpage * page, SDL_Surface * img, int row, int fx, int fy, int x0, int y0,
                  int x1, int y1, const uint8_t * visible)
{
    int i = page_index(page);
    int w = x1 - x0 + 1, h = y1 - y0 + 1;
    if (i < 0 || pages[i].count >= MAX_DRAWS || w <= 0 || h <= 0 || w > MAX_W || h > MAX_H)
        return;
    struct draw * d = &pages[i].draws[pages[i].count++];
    d->img          = img;
    d->row          = row;
    d->fx           = fx;
    d->fy           = fy;
    d->x0           = x0;
    d->y0           = y0;
    d->x1           = x1;
    d->y1           = y1;
    for (int y = 0; y < h; y++)
        memcpy(d->visible[y], visible + y * w, w);
}

int hires_overlaps(struct fpage * page, int x0, int y0, int x1, int y1)
{
    int i = page_index(page);
    if (i < 0)
        return 0;
    for (int k = 0; k < pages[i].count; k++)
    {
        struct draw * d = &pages[i].draws[k];
        if (d->img && x0 <= d->x1 && x1 >= d->x0 && y0 <= d->y1 && y1 >= d->y0)
            return 1;
    }
    return 0;
}

void hires_record_sprite(struct fpage * page, int x0, int y0, int x1, int y1,
                         const uint8_t * pixels)
{
    hires_record(page, NULL, 0, 0, 0, x0, y0, x1, y1, pixels);
}

/* an ordinary sprite drawn after a painted one: its pixels through the page's
   current palette, scaled up without smoothing */
static void draw_sprite(SDL_Renderer * r, SDL_Surface * page_surface, const struct draw * d,
                        SDL_FRect * to)
{
    int w = d->x1 - d->x0 + 1, h = d->y1 - d->y0 + 1;
    if (!page_surface->format->palette)
        return;
    const SDL_Color * pal = page_surface->format->palette->colors;
    int               n   = page_surface->format->palette->ncolors;
    SDL_Surface *     part =
        SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!part)
        return;
    for (int y = 0; y < h; y++)
    {
        uint32_t * dst = (uint32_t *)((uint8_t *)part->pixels + y * part->pitch);
        for (int x = 0; x < w; x++)
        {
            int c  = d->visible[y][x];
            dst[x] = (c == 255 || c >= n)
                         ? 0
                         : 0xff000000u | (pal[c].r << 16) | (pal[c].g << 8) | pal[c].b;
        }
    }
    SDL_Texture * t = SDL_CreateTextureFromSurface(r, part);
    SDL_FreeSurface(part);
    if (!t)
        return;
    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    SDL_SetTextureScaleMode(t, SDL_ScaleModeNearest);
    SDL_RenderCopyF(r, t, NULL, to);
    SDL_DestroyTexture(t);
}

void hires_draw(SDL_Renderer * r, SDL_Surface * page_surface, const SDL_Rect * sr,
                const SDL_Rect * dr)
{
    if (!hires_enabled || sr->w <= 0 || sr->h <= 0)
        return;
    for (int i = 0; i < 2; i++)
    {
        if (!pages[i].page || pages[i].page->ri_page->BitMap->Surface != page_surface)
            continue;
        float sx = (float)dr->w / sr->w, sy = (float)dr->h / sr->h;
        SDL_RenderSetClipRect(r, dr);
        for (int k = 0; k < pages[i].count; k++)
        {
            struct draw * d = &pages[i].draws[k];
            if (!d->img)
            {
                SDL_FRect to = {dr->x + (d->x0 - sr->x) * sx, dr->y + (d->y0 - sr->y) * sy,
                                (d->x1 - d->x0 + 1) * sx, (d->y1 - d->y0 + 1) * sy};
                draw_sprite(r, page_surface, d, &to);
                continue;
            }
            /* the painted strip's scale: frames are a whole multiple of the sheet's */
            int frame_w = 0;
            for (int s = 0; s < NUM_SETS; s++)
                if (sets[s].img == d->img && sets[s].sheet)
                    frame_w = sets[s].sheet->w;
            if (frame_w <= 0)
                continue;
            int Z = d->img->w / frame_w;
            int w = d->x1 - d->x0 + 1, h = d->y1 - d->y0 + 1;

            SDL_Surface * part =
                SDL_CreateRGBSurfaceWithFormat(0, w * Z, h * Z, 32, SDL_PIXELFORMAT_ARGB8888);
            if (!part)
                continue;
            SDL_FillRect(part, NULL, 0);
            int frame_h = 0;
            for (int s = 0; s < NUM_SETS; s++)
                if (sets[s].img == d->img)
                    frame_h = d->img->h / sets[s].count;
            for (int y = 0; y < h * Z; y++)
            {
                int ly = y / Z;
                int iy = d->row * frame_h + (d->y0 - d->fy) * Z + y;
                if (iy < 0 || iy >= d->img->h)
                    continue;
                const uint32_t * src =
                    (const uint32_t *)((const uint8_t *)d->img->pixels + iy * d->img->pitch);
                uint32_t * dst = (uint32_t *)((uint8_t *)part->pixels + y * part->pitch);
                for (int x = 0; x < w * Z; x++)
                {
                    int ix = (d->x0 - d->fx) * Z + x;
                    if (ix >= 0 && ix < d->img->w && d->visible[ly][x / Z])
                        dst[x] = src[ix];
                }
            }
            SDL_Texture * t = SDL_CreateTextureFromSurface(r, part);
            SDL_FreeSurface(part);
            if (!t)
                continue;
            SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
            SDL_SetTextureScaleMode(t, SDL_ScaleModeLinear);
            SDL_FRect to = {dr->x + (d->x0 - sr->x) * sx, dr->y + (d->y0 - sr->y) * sy, w * sx,
                            h * sy};
            SDL_RenderCopyF(r, t, NULL, &to);
            SDL_DestroyTexture(t);
        }
        SDL_RenderSetClipRect(r, NULL);
    }
}
