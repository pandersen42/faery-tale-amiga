// hires.c - high-resolution replacements for sprite frames (see hires.h)

#include "hires.h"

#include "ftale.h"

#include <SDL_image.h>
#include <stdio.h>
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
    /* objects lying about: see utility/sprites/paintitems.sh. Frame 30 is the
       bow carried while walking, drawn with the hero, so it is left alone */
    {"assets/shape_3_Objects_16x16_x116.png", 8, 22, "assets/hires/shape_3_Objects_frames_8-29.png",
     NULL, NULL},
    {"assets/shape_3_Objects_16x16_x116.png", 31, 1, "assets/hires/shape_3_Objects_frames_31.png",
     NULL, NULL},
    {"assets/shape_3_Objects_16x16_x116.png", 99, 1, "assets/hires/shape_3_Objects_frames_99.png",
     NULL, NULL},
    {"assets/shape_3_Objects_16x16_x116.png", 102, 1, "assets/hires/shape_3_Objects_frames_102.png",
     NULL, NULL},
    {"assets/shape_3_Objects_16x16_x116.png", 114, 1, "assets/hires/shape_3_Objects_frames_114.png",
     NULL, NULL},
    /* the standing characters: see utility/sprites/paintfigures.sh */
    {"assets/shape_13_Wizard-Priest_16x32_x8.png", 0, 8, "assets/hires/shape_13_Wizard-Priest_frames_0-7.png", NULL,
     NULL},
    {"assets/shape_14_Royal-Set_16x32_x8.png", 0, 8, "assets/hires/shape_14_Royal-Set_frames_0-7.png", NULL,
     NULL},
    {"assets/shape_15_Bartender_16x32_x8.png", 0, 8, "assets/hires/shape_15_Bartender_frames_0-7.png", NULL,
     NULL},
    {"assets/shape_16_Witch_16x32_x8.png", 0, 8, "assets/hires/shape_16_Witch_frames_0-7.png", NULL,
     NULL},
    {"assets/shape_17_Ranger-Beggar_16x32_x8.png", 0, 8, "assets/hires/shape_17_Ranger-Beggar_frames_0-7.png", NULL,
     NULL},
};
#define NUM_SETS ((int)(sizeof(sets) / sizeof(sets[0])))

#define MAX_DRAWS 96 /* painted frames and the sprites drawn over them, per page */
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

/* MARK: painted pages */

#define MAX_SHADOWS 8

/* A bitmap's painted copy, zx by zy painted pixels to each of its own. ink is
   transparent where there is nothing painted, so the game's own shows. A
   bitmap with words drawn on it (hires_words) keeps what is loaded into it as
   a base under the ink, and a copy of the game's own of that, lowbase, which
   tells a fill that clears to the background from one that paints a colour. */
static struct
{
    struct BitMap * bm;
    int             zx, zy;
    int             words, keep;
    SDL_Surface *   ink;
    SDL_Surface *   base;
    SDL_Surface *   lowbase;
    SDL_Texture *   ink_tex;
    SDL_Texture *   base_tex;
    int             ink_dirty, base_dirty;
} shadows[MAX_SHADOWS];

static Uint8 fade_r = 255, fade_g = 255, fade_b = 255;

extern USHORT textcolors[];

static SDL_Surface * new_layer(int w, int h)
{
    SDL_Surface * s = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
    if (s)
    {
        SDL_FillRect(s, NULL, 0);
        SDL_SetSurfaceBlendMode(s, SDL_BLENDMODE_NONE);
    }
    return s;
}

static int find_shadow(struct BitMap * bm)
{
    for (int i = 0; i < MAX_SHADOWS; i++)
        if (shadows[i].bm == bm)
            return i;
    return -1;
}

static int new_shadow(struct BitMap * bm, int zx, int zy)
{
    int i = find_shadow(bm);
    if (i >= 0 && shadows[i].ink)
        return (shadows[i].zx == zx && shadows[i].zy == zy) ? i : -1;
    if (!bm->Surface)
        return -1;
    for (i = i >= 0 ? i : 0; i < MAX_SHADOWS; i++)
        if (!shadows[i].bm || (shadows[i].bm == bm && !shadows[i].ink))
        {
            shadows[i].ink = new_layer(bm->Surface->w * zx, bm->Surface->h * zy);
            if (!shadows[i].ink)
                return -1;
            shadows[i].bm        = bm;
            shadows[i].zx        = zx;
            shadows[i].zy        = zy;
            shadows[i].ink_dirty = 1;
            return i;
        }
    return -1;
}

static SDL_Rect zoomed(int i, int x, int y, int w, int h)
{
    SDL_Rect r = {x * shadows[i].zx, y * shadows[i].zy, w * shadows[i].zx, h * shadows[i].zy};
    return r;
}

static void free_shadow(int i)
{
    if (shadows[i].ink_tex)
        SDL_DestroyTexture(shadows[i].ink_tex);
    if (shadows[i].base_tex)
        SDL_DestroyTexture(shadows[i].base_tex);
    if (shadows[i].ink)
        SDL_FreeSurface(shadows[i].ink);
    if (shadows[i].base)
        SDL_FreeSurface(shadows[i].base);
    if (shadows[i].lowbase)
        SDL_FreeSurface(shadows[i].lowbase);
    memset(&shadows[i], 0, sizeof shadows[i]);
}

/* the painted version of a picture in assets/, if it is a whole multiple of
   w x h; its scale in *zx, *zy */
static SDL_Surface * load_painted(const char * file, int w, int h, int * zx, int * zy)
{
    const char * base = strrchr(file, '/');
    char         path[256];
    snprintf(path, sizeof path, "assets/hires/%s", base ? base + 1 : file);
    SDL_Surface * raw = IMG_Load(path);
    if (!raw)
        return NULL;
    SDL_Surface * img = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_ARGB8888, 0);
    SDL_FreeSurface(raw);
    if (img && (img->w % w || img->h % h || img->w < w || img->h < h))
    {
        RUNLOGF("... painted %s: %d x %d, not a multiple of %d x %d", path, img->w, img->h, w, h);
        SDL_FreeSurface(img);
        return NULL;
    }
    if (img)
    {
        *zx = img->w / w;
        *zy = img->h / h;
        SDL_SetSurfaceBlendMode(img, SDL_BLENDMODE_NONE);
    }
    return img;
}

void hires_page_load(const char * file, struct BitMap * bm, int x, int y, int w, int h)
{
    int           zx = 0, zy = 0;
    SDL_Surface * img = load_painted(file, w, h, &zx, &zy);
    int           i   = img ? new_shadow(bm, zx, zy) : find_shadow(bm);
    if (i < 0)
    {
        if (img)
            SDL_FreeSurface(img);
        return;
    }
    SDL_Rect to = zoomed(i, x, y, w, h);
    SDL_FillRect(shadows[i].ink, &to, 0);
    shadows[i].ink_dirty = 1;
    if (shadows[i].words)
    {
        if (!shadows[i].base)
            shadows[i].base = new_layer(shadows[i].ink->w, shadows[i].ink->h);
        if (!shadows[i].lowbase)
            shadows[i].lowbase =
                SDL_CreateRGBSurfaceWithFormat(0, bm->Surface->w, bm->Surface->h, 8,
                                               SDL_PIXELFORMAT_INDEX8);
        if (shadows[i].base && shadows[i].lowbase)
        {
            if (img)
                SDL_BlitSurface(img, NULL, shadows[i].base, &to);
            else
                SDL_FillRect(shadows[i].base, &to, 0);
            shadows[i].base_dirty = 1;
            for (int r = 0; r < h && y + r < bm->Surface->h; r++)
                if (x >= 0 && x + w <= bm->Surface->w)
                    memcpy((Uint8 *)shadows[i].lowbase->pixels + (y + r) * shadows[i].lowbase->pitch + x,
                           (Uint8 *)bm->Surface->pixels + (y + r) * bm->Surface->pitch + x, w);
        }
    }
    else if (img)
        SDL_BlitSurface(img, NULL, shadows[i].ink, &to);
    if (img)
        SDL_FreeSurface(img);
}

void hires_page_attach(struct BitMap * bm, const char * file)
{
    int           zx = 0, zy = 0;
    SDL_Surface * img = load_painted(file, bm->Surface->w, bm->Surface->h, &zx, &zy);
    int           i   = img ? new_shadow(bm, zx, zy) : -1;
    if (i >= 0)
    {
        SDL_BlitSurface(img, NULL, shadows[i].ink, NULL);
        shadows[i].keep = 1;
    }
    RUNLOGF("... painted %s: %s", file, i >= 0 ? "attached" : "none");
    if (img)
        SDL_FreeSurface(img);
}

void hires_words(struct BitMap * bm)
{
    int had = find_shadow(bm);
    if (had >= 0)
    {
        shadows[had].words = shadows[had].keep = 1;
        return;
    }
    for (int i = 0; i < MAX_SHADOWS; i++)
        if (!shadows[i].bm)
        {
            /* its scale is set by the first painted picture loaded into it */
            shadows[i].bm    = bm;
            shadows[i].words = 1;
            shadows[i].keep  = 1;
            return;
        }
}

/* a words bitmap's shadow before anything painted is loaded has no ink yet */
static int live(int i)
{
    return i >= 0 && shadows[i].ink;
}

void hires_page_blit(struct BitMap * src, int sx, int sy, struct BitMap * dst, int dx, int dy,
                     int w, int h)
{
    int s = find_shadow(src);
    if (!live(s))
        s = -1;
    int d = s >= 0 ? new_shadow(dst, shadows[s].zx, shadows[s].zy) : find_shadow(dst);
    if (!live(d) || w <= 0 || h <= 0)
        return;
    SDL_Rect to = zoomed(d, dx, dy, w, h);
    if (s >= 0 && shadows[s].zx == shadows[d].zx && shadows[s].zy == shadows[d].zy)
    {
        SDL_Rect from = zoomed(s, sx, sy, w, h);
        SDL_BlitSurface(shadows[s].ink, &from, shadows[d].ink, &to);
    }
    else
        SDL_FillRect(shadows[d].ink, &to, 0);
    shadows[d].ink_dirty = 1;
}

static Uint32 pen_colour(int pen)
{
    USHORT c = (pen >= 0 && pen < 20) ? textcolors[pen] : 0;
    return 0xff000000u | (((c >> 8) & 15) * 17u << 16) | (((c >> 4) & 15) * 17u << 8) |
           (c & 15) * 17u;
}

/* fill part of a words bitmap's ink with a pen: where the background loaded
   into it is mostly that pen, the fill clears to it, otherwise it paints */
static void fill_ink(int i, int x, int y, int w, int h, int pen)
{
    SDL_Surface * low = shadows[i].lowbase;
    if (!low || w <= 0 || h <= 0)
        return;
    int same = 0, all = 0;
    for (int r = y; r < y + h; r++)
        for (int c = x; c < x + w; c++)
            if (r >= 0 && c >= 0 && r < low->h && c < low->w)
            {
                all++;
                same += ((Uint8 *)low->pixels)[r * low->pitch + c] == pen;
            }
    SDL_Rect to = zoomed(i, x, y, w, h);
    SDL_FillRect(shadows[i].ink, &to, same * 2 >= all ? 0 : pen_colour(pen));
    shadows[i].ink_dirty = 1;
}

void hires_fill(struct BitMap * bm, int x0, int y0, int x1, int y1, int pen)
{
    int i = find_shadow(bm);
    if (!live(i))
        return;
    if (shadows[i].words)
        fill_ink(i, x0, y0, x1 - x0 + 1, y1 - y0 + 1, pen);
    else
    {
        SDL_Rect to = zoomed(i, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
        SDL_FillRect(shadows[i].ink, &to, 0);
        shadows[i].ink_dirty = 1;
    }
}

void hires_scroll(struct BitMap * bm, int dx, int dy, int x0, int y0, int x1, int y1, int pen)
{
    int i = find_shadow(bm);
    if (!live(i) || !shadows[i].words || dx != 0 || dy <= 0)
    {
        if (live(i))
            hires_fill(bm, x0, y0, x1, y1, -1);
        return;
    }
    SDL_Surface * s  = shadows[i].ink;
    SDL_Rect      r  = zoomed(i, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
    int           by = dy * shadows[i].zy;
    for (int row = r.y; row + by < r.y + r.h; row++)
        memmove((Uint8 *)s->pixels + row * s->pitch + r.x * 4,
                (Uint8 *)s->pixels + (row + by) * s->pitch + r.x * 4, r.w * 4);
    fill_ink(i, x0, y1 - dy + 1, x1 - x0 + 1, dy, pen);
    shadows[i].ink_dirty = 1;
}

/* MARK: painted words */

/* a font's painted letters: assets/hires/<font>.png, one cell per character
   from 32 to 126 in a row, and <font>.txt: cell width and height, the
   baseline's row in a cell, the margin left of where each letter starts,
   then each letter's advance */
#define MAX_FONTS 4
static struct
{
    char          name[32];
    SDL_Surface * img;
    int           cw, ch, base, margin, adv[95];
} fonts[MAX_FONTS];

static int font_index(const char * name)
{
    for (int i = 0; i < MAX_FONTS; i++)
        if (fonts[i].name[0] && !strcmp(fonts[i].name, name))
            return fonts[i].img ? i : -1;
    for (int i = 0; i < MAX_FONTS; i++)
        if (!fonts[i].name[0])
        {
            char path[256];
            snprintf(fonts[i].name, sizeof fonts[i].name, "%s", name);
            snprintf(path, sizeof path, "assets/hires/%s.txt", name);
            FILE * f  = fopen(path, "r");
            int    ok = f && fscanf(f, "%d %d %d %d", &fonts[i].cw, &fonts[i].ch, &fonts[i].base,
                                    &fonts[i].margin) == 4;
            for (int k = 0; ok && k < 95; k++)
                ok = fscanf(f, "%d", &fonts[i].adv[k]) == 1;
            if (f)
                fclose(f);
            snprintf(path, sizeof path, "assets/hires/%s.png", name);
            SDL_Surface * raw = ok ? IMG_Load(path) : NULL;
            if (raw)
            {
                fonts[i].img = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_ARGB8888, 0);
                SDL_FreeSurface(raw);
                SDL_SetSurfaceBlendMode(fonts[i].img, SDL_BLENDMODE_BLEND);
            }
            RUNLOGF("... painted letters %s: %s", name, fonts[i].img ? "loaded" : "none");
            return fonts[i].img ? i : -1;
        }
    return -1;
}

void hires_text(struct BitMap * bm, const char * font, int x, int baseline, int top, int width,
                int height, const char * s, const unsigned char * advances, int len, int fg, int bg)
{
    int i = find_shadow(bm);
    if (!live(i) || !shadows[i].words)
    {
        if (live(i))
            hires_fill(bm, x, top, x + width - 1, top + height - 1, -1);
        return;
    }
    fill_ink(i, x, top, width, height, bg);
    int f = font_index(font);
    if (f < 0)
        return;
    int    zx = shadows[i].zx, zy = shadows[i].zy;
    Uint32 c  = pen_colour(fg);
    SDL_SetSurfaceColorMod(fonts[f].img, (c >> 16) & 255, (c >> 8) & 255, c & 255);
    int by = (baseline + 1) * zy - zy / 3; /* the baseline, painted */
    /* the letters are set at their own widths; where the game goes on with a
       line just where it left off, the painted line goes on where it ended */
    static struct BitMap * last_bm;
    static int             last_y, last_end, last_at;
    int                    total = 0, game = 0;
    for (int k = 0; k < len; k++)
    {
        game += advances[k];
        if (s[k] >= 32 && s[k] < 127)
            total += fonts[f].adv[s[k] - 32];
    }
    double at = x * zx;
    if (bm == last_bm && baseline == last_y && x == last_end)
        at = last_at;
    /* no further than the game's own would reach, and its end of the line */
    int    room    = (x + game) * zx + zx * 4 - (int)at;
    double squeeze = total > room && room > 0 ? (double)room / total : 1.0;
    for (int k = 0; k < len; k++)
    {
        if (s[k] < 32 || s[k] >= 127)
            continue;
        int g = s[k] - 32;
        if (s[k] != ' ')
        {
            SDL_Rect from = {g * fonts[f].cw, 0, fonts[f].cw, fonts[f].ch};
            SDL_Rect to   = {(int)(at - fonts[f].margin * squeeze), by - fonts[f].base,
                             (int)(fonts[f].cw * squeeze + 0.5), fonts[f].ch};
            SDL_BlitScaled(fonts[f].img, &from, shadows[i].ink, &to);
        }
        at += fonts[f].adv[g] * squeeze;
    }
    last_bm  = bm;
    last_y   = baseline;
    last_end = x + game;
    last_at  = (int)at;
    shadows[i].ink_dirty = 1;
}

void hires_page_fade(int r, int g, int b)
{
    fade_r = r * 255 / 100;
    fade_g = g * 255 / 100;
    fade_b = b * 255 / 100;
}

void hires_pages_end(void)
{
    for (int i = 0; i < MAX_SHADOWS; i++)
        if (shadows[i].bm && !shadows[i].keep)
            free_shadow(i);
}

static void draw_layer(SDL_Renderer * r, SDL_Surface * layer, SDL_Texture ** tex, int * dirty,
                       const SDL_Rect * from, const SDL_Rect * dr, Uint8 cr, Uint8 cg, Uint8 cb)
{
    if (!layer)
        return;
    if (!*tex)
    {
        *tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, layer->w,
                                 layer->h);
        if (!*tex)
            return;
        SDL_SetTextureBlendMode(*tex, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(*tex, SDL_ScaleModeLinear);
        *dirty = 1;
    }
    if (*dirty)
    {
        SDL_UpdateTexture(*tex, NULL, layer->pixels, layer->pitch);
        *dirty = 0;
    }
    SDL_SetTextureColorMod(*tex, cr, cg, cb);
    SDL_RenderCopy(r, *tex, from, dr);
}

static void draw_shadow(SDL_Renderer * r, SDL_Surface * page_surface, const SDL_Rect * sr,
                        const SDL_Rect * dr)
{
    for (int i = 0; i < MAX_SHADOWS; i++)
    {
        if (!live(i) || shadows[i].bm->Surface != page_surface)
            continue;
        Uint8 cr = fade_r, cg = fade_g, cb = fade_b;
        if (shadows[i].words && page_surface->format->palette)
        {
            /* the words' viewport fades through its colours: white is pen 1 */
            SDL_Color w = page_surface->format->palette->colors[1];
            cr = w.r, cg = w.g, cb = w.b;
        }
        SDL_Rect from = zoomed(i, sr->x, sr->y, sr->w, sr->h);
        draw_layer(r, shadows[i].base, &shadows[i].base_tex, &shadows[i].base_dirty, &from, dr,
                   cr, cg, cb);
        draw_layer(r, shadows[i].ink, &shadows[i].ink_tex, &shadows[i].ink_dirty, &from, dr, cr,
                   cg, cb);
    }
}

void hires_draw(SDL_Renderer * r, SDL_Surface * page_surface, const SDL_Rect * sr,
                const SDL_Rect * dr)
{
    if (!hires_enabled || sr->w <= 0 || sr->h <= 0)
        return;
    draw_shadow(r, page_surface, sr, dr);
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
