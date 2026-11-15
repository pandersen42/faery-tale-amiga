// paintmap.c - painted ground under the map (see paintmap.h)
//
// A trial of way A in DRAWTHINGS-GRAPHICS.md. Each frame, every pixel of the map page that
// still shows its tile's own pixel, and whose colour is a kind of ground in
// assets/hires/map/kinds.txt, is drawn from that kind's painted texture at its place in the
// world, so neighbouring tiles carry on from each other. Everything else (walls, roofs, trees,
// and anything drawn over the tiles: figures, objects, effects) stays as the game draws it.
// The textures are painted by utility/sprites/paintmap.sh; utility/sprites/maptiles.swift makes
// the same picture offline.
//
// Painted tiles (ways B and C): a tile with a painting in assets/hires/map/tiles/<set>-<tile>.png
// (64 x 128, 4 to a game pixel, see-through where the tile is ground) has every pixel that still
// shows it drawn from that painting, over the painted ground: all of such a tile is painted
// ground underneath, filled from the nearest ground where it isn't ground itself. They're painted by
// utility/sprites/painttiles.sh.

#include "paintmap.h"
#include "par.h"

#include "ftale.h"
#include "hires.h"

#include <SDL_image.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int paintmap_enabled = 1; /* off with -pixelmap */

static float fade_r = 1, fade_g = 1, fade_b = 1, fade_gb = 0;

void paintmap_fade(int r, int g, int b, int g2)
{
    fade_r = r / 100.0f, fade_g = g / 100.0f, fade_b = b / 100.0f, fade_gb = g2 / 100.0f;
}

extern struct need current_loads;

#define MAX_KINDS 64 /* kinds.txt has 50; past this a kind is left out, said once in the run log */
#define TEX       512 /* a texture's size here: painted at 8 pixels to a game pixel, shown at 4 */
#define NONE      255

static int      loaded, failed;
static int      nkinds;
static char     kind_name[MAX_KINDS][32];
static uint32_t tex[MAX_KINDS]
                   [TEX * TEX]; /* 0xRRGGBB; a kind drawn with another's reads that one's */
static int      have_tex[MAX_KINDS];       /* a kind with no texture is kept as it is */
/* "shadow>grass": a kind drawn with another's texture (base), coloured by how its own colour
   differs from that kind's, so a building's shadow on the grass is darker grass */
static int base[MAX_KINDS];
/* "rockshade^rock": not ground but the game's own pixels, crisp as they are drawn, with the
   grain of another kind's texture over them (a mountain's navy shadow face, cracked as the
   painted rock is). It never blends with the ground round it */
static int   grain[MAX_KINDS];
static float tex_mean[MAX_KINDS];   /* a texture's mean brightness, for its grain */
static float tex_hue[MAX_KINDS][3]; /* and its mean colour's share of each of red, green, blue */

/* the kinds list: set, which tiles (bit per tile, all if none given), which rows of them (bit
   per row, all if none given: "680:56@0-6,25-31"), colour, kind */
#define MAX_RULES                                                                                  \
    320 /* kinds.txt has 253 rules; past this the rest are left out, said in the run log */
static struct
{
    int      set;
    uint64_t tiles;
    uint32_t rows;
    uint32_t rgb;
    int      kind, particular;
} rules[MAX_RULES];
static int nrules;

/* each loaded tile set's pixels sorted into kinds */
static struct
{
    int           set;
    SDL_Surface * surface;
    uint8_t       kind[64][32][16];
    uint8_t       under[64][32][16]; /* each tile's ground with the gaps filled from the nearest ground: under a painted tile */
    int           main_index[MAX_KINDS], main_count[MAX_KINDS];
} sets[4];

static int kind_index(const char * name)
{
    for (int i = 0; i < nkinds; i++)
        if (strcmp(kind_name[i], name) == 0)
            return i;
    if (nkinds >= MAX_KINDS)
    {
        static int told;
        if (!told++)
            RUNLOGF("!!! paintmap: more than MAX_KINDS (%d) kinds in kinds.txt; \"%s\" and any after "
                    "it are left out, so their ground stays as pixels (said once)",
                    MAX_KINDS, name);
        return -1;
    }
    snprintf(kind_name[nkinds], sizeof(kind_name[0]), "%s", name);
    base[nkinds]    = nkinds;
    const char * gt = strchr(name, '>');
    if (!gt)
        gt = strchr(name, '^');
    int k    = nkinds++;
    grain[k] = gt && *gt == '^';
    if (gt)
    {
        int b = kind_index(gt + 1);
        if (b >= 0)
            base[k] = b;
    }
    return k;
}

/* a texture pixel's brightness */
static float lum(uint32_t c)
{
    return 0.3f * ((c >> 16) & 255) + 0.59f * ((c >> 8) & 255) + 0.11f * (c & 255);
}

static int load_texture(int k)
{
    char path[128];
    if (base[k] != k)
    {
        if (!have_tex[base[k]] && !(have_tex[base[k]] = load_texture(base[k])))
            return 0;
        return 1; /* drawn from tex[base[k]] */
    }
    snprintf(path, sizeof(path), "assets/hires/map/%s.png", kind_name[k]);
    SDL_Surface * img = IMG_Load(path);
    if (!img)
        return 0;
    SDL_Surface * rgb = SDL_ConvertSurfaceFormat(img, SDL_PIXELFORMAT_ARGB8888, 0);
    SDL_FreeSurface(img);
    if (!rgb)
        return 0;
    /* down to TEX x TEX, each pixel the mean of the pixels it covers */
    int f = rgb->w / TEX;
    if (f < 1 || rgb->h / f < TEX)
    {
        SDL_FreeSurface(rgb);
        return 0;
    }
    for (int y = 0; y < TEX; y++)
        for (int x = 0; x < TEX; x++)
        {
            unsigned r = 0, g = 0, b = 0;
            for (int yy = 0; yy < f; yy++)
            {
                const uint32_t * p = pixel_row(rgb, y * f + yy);
                for (int xx = 0; xx < f; xx++)
                {
                    uint32_t c = p[x * f + xx];
                    r += (c >> 16) & 255, g += (c >> 8) & 255, b += c & 255;
                }
            }
            unsigned n         = f * f;
            tex[k][y * TEX + x] = (r / n) << 16 | (g / n) << 8 | (b / n);
        }
    SDL_FreeSurface(rgb);
    double sum = 0, part[3] = {0, 0, 0};
    for (int i = 0; i < TEX * TEX; i++)
    {
        sum += lum(tex[k][i]);
        for (int c = 0; c < 3; c++)
            part[c] += (tex[k][i] >> (16 - 8 * c)) & 255;
    }
    tex_mean[k] = (float)(sum / (TEX * TEX));
    for (int c = 0; c < 3; c++)
        tex_hue[k][c] = (float)(part[c] / (part[0] + part[1] + part[2] + 1));
    return 1;
}

/* "3,5-7": a bit for each number below n, up to the first character that isn't part of it */
static uint64_t parse_bits(const char * p, int n)
{
    uint64_t bits = 0;
    while (*p >= '0' && *p <= '9')
    {
        char * e;
        int    a = (int)strtol(p, &e, 10), b = a;
        if (*e == '-')
            b = (int)strtol(e + 1, &e, 10);
        for (int t = a; t <= b && t < n; t++)
            bits |= 1ull << t;
        p = *e == ',' ? e + 1 : e;
        if (*e != ',')
            break;
    }
    return bits;
}

/* reads a kinds list into rules[] and kind_name[], starting afresh; returns the rules kept */
int paintmap_load_kinds(FILE * f)
{
    nkinds = nrules = 0;
    memset(have_tex, 0, sizeof(have_tex));
    char line[256];
    while (fgets(line, sizeof(line), f))
    {
        char where[64], colour[16], kind[32];
        if (line[0] == '#' || sscanf(line, "%63s %15s %31s", where, colour, kind) != 3)
            continue;
        if (nrules >= MAX_RULES)
        {
            RUNLOGF("!!! paintmap: more than MAX_RULES (%d) lines in kinds.txt; \"%s %s %s\" and "
                    "the lines after it are left out",
                    MAX_RULES, where, colour, kind);
            break;
        }
        int k = kind_index(kind);
        if (k < 0)
            continue;
        rules[nrules].set   = atoi(where);
        rules[nrules].rgb   = (uint32_t)strtoul(colour, NULL, 16);
        rules[nrules].kind  = k;
        rules[nrules].tiles = ~0ull;
        rules[nrules].rows       = ~0u;
        char * colon        = strchr(where, ':');
        char * at                = strchr(where, '@');
        rules[nrules].particular = (rules[nrules].set != 0) + (colon != NULL) + (at != NULL);
        if (colon)
            rules[nrules].tiles = parse_bits(colon + 1, 64);
        if (at)
            rules[nrules].rows = (uint32_t)parse_bits(at + 1, 32);
        nrules++;
    }
    return nrules;
}

static void load(void)
{
    loaded   = 1;
    FILE * f = fopen("assets/hires/map/kinds.txt", "r");
    if (!f)
    {
        failed = 1;
        return;
    }
    paintmap_load_kinds(f);
    fclose(f);
    for (int k = 0; k < nkinds; k++)
        if (!have_tex[k] && strcmp(kind_name[k], "keep") != 0 && !(have_tex[k] = load_texture(k)))
            fprintf(stderr, "paintmap: no texture for %s, so it is kept\n", kind_name[k]);
    for (int i = 0; i < 4; i++)
        sets[i].set = -1;
}

/* the kind the most particular rule gives this pixel (in that row of its tile), or NONE; with
   textured, only rules whose kind has a texture, or is "keep", count */
static int rule_kind(int set, int tile, int row, uint32_t rgb, int textured)
{
    int best = NONE, how = -1;
    for (int r = 0; r < nrules; r++)
    {
        int k = rules[r].kind;
        if ((rules[r].set == 0 || rules[r].set == set) && (rules[r].tiles >> tile & 1) &&
            (rules[r].rows >> row & 1) && rules[r].rgb == rgb && rules[r].particular > how &&
            (!textured || have_tex[k] || strcmp(kind_name[k], "keep") == 0))
            best = k, how = rules[r].particular;
    }
    return best;
}

static int kind_of(int set, int tile, int row, uint32_t rgb)
{
    /* the most particular rule wins; a rule whose kind is "keep" keeps the pixel, so a set can
       opt out of a rule for every set (the indoor greens, which aren't grass) */
    int best = rule_kind(set, tile, row, rgb, 1);
    return best != NONE && !have_tex[best] ? NONE : best;
}

/* for the tests (tests/kinds.c): what the kinds list read holds */
int paintmap_kind_count(void)
{
    return nkinds;
}

const char * paintmap_kind_name(int k)
{
    return k >= 0 && k < nkinds ? kind_name[k] : NULL;
}

int paintmap_kind_base(int k)
{
    return k >= 0 && k < nkinds ? base[k] : -1;
}

int paintmap_kind_grain(int k)
{
    return k >= 0 && k < nkinds && grain[k];
}

int paintmap_rule_kind(int set, int tile, uint32_t rgb)
{
    return paintmap_rule_kind_row(set, tile, 0, rgb);
}

int paintmap_rule_kind_row(int set, int tile, int row, uint32_t rgb)
{
    int k = rule_kind(set, tile, row, rgb, 0);
    return k == NONE ? -1 : k;
}

/* sorts a newly loaded tile set's pixels into kinds */
static void sort_set(int slot)
{
    SDL_Surface * s = image_surface[slot];
    sets[slot].set     = current_loads.image[slot];
    sets[slot].surface = s;
    memset(sets[slot].main_count, 0, sizeof(sets[slot].main_count));
    int count[MAX_KINDS][256];
    memset(count, 0, sizeof(count));
    if (!s || s->format->BytesPerPixel != 1 || !s->format->palette)
    {
        memset(sets[slot].kind, NONE, sizeof(sets[slot].kind));
        return;
    }
    const SDL_Color * pal = s->format->palette->colors;
    for (int t = 0; t < 64; t++)
        for (int y = 0; y < 32; y++)
        {
            const uint8_t * p = (const uint8_t *)s->pixels + (t * 32 + y) * s->pitch;
            for (int x = 0; x < 16; x++)
            {
                SDL_Color c = pal[p[x]];
                int       k = kind_of(sets[slot].set, t, y, (uint32_t)c.r << 16 | c.g << 8 | c.b);
                sets[slot].kind[t][y][x] = (uint8_t)k;
                if (k != NONE)
                    count[k][p[x]]++;
            }
        }
    /* each tile's ground with its other pixels filled from the ground round them, a ring at a
       time: what a painted tile has under it, so a field of things on sand and grass keeps the
       line between the two rather than becoming all one */
    for (int t = 0; t < 64; t++)
    {
        memcpy(sets[slot].under[t], sets[slot].kind[t], sizeof sets[slot].under[t]);
        for (int changed = 1; changed;)
        {
            uint8_t before[32][16];
            memcpy(before, sets[slot].under[t], sizeof before);
            changed = 0;
            for (int y = 0; y < 32; y++)
                for (int x = 0; x < 16; x++)
                {
                    if (before[y][x] != NONE)
                        continue;
                    int n[MAX_KINDS] = {0}, best = NONE;
                    for (int dy = -1; dy <= 1; dy++)
                        for (int dx = -1; dx <= 1; dx++)
                            if (y + dy >= 0 && y + dy < 32 && x + dx >= 0 && x + dx < 16 &&
                                before[y + dy][x + dx] != NONE)
                                n[before[y + dy][x + dx]]++;
                    for (int k = 0; k < nkinds; k++)
                        if (n[k] > 0 && (best == NONE || n[k] > n[best]))
                            best = k;
                    if (best != NONE)
                        sets[slot].under[t][y][x] = (uint8_t)best, changed = 1;
                }
        }
    }
    /* each kind's commonest colour: the one whose changes the painting follows */
    for (int k = 0; k < nkinds; k++)
        for (int c = 0; c < 256; c++)
            if (count[k][c] > sets[slot].main_count[k])
                sets[slot].main_count[k] = count[k][c], sets[slot].main_index[k] = c;
}

/* a kind's commonest colour index over the loaded tile sets, and that set's own colours */
static int main_colour(int k, const SDL_Color ** ref)
{
    int best = -1, idx = 0;
    for (int i = 0; i < 4; i++)
        if (sets[i].main_count[k] > best)
        {
            best = sets[i].main_count[k], idx = sets[i].main_index[k];
            if (ref)
                *ref = sets[i].surface->format->palette->colors;
        }
    return idx;
}

/* painted tiles, by set ((set - 200) / 40) and tile: 64 x 128 ARGB, or NULL */
#define TILE_SETS 17
#define PTW       64
#define PTH       128
static uint32_t * painted[TILE_SETS][64];
static uint8_t    painted_tried[TILE_SETS][64];

static uint32_t * painted_tile(int set, int tile)
{
    int i = (set - 200) / 40;
    if (i < 0 || i >= TILE_SETS || (set - 200) % 40 != 0)
        return NULL;
    if (!painted_tried[i][tile])
    {
        painted_tried[i][tile] = 1;
        char path[96];
        snprintf(path, sizeof(path), "assets/hires/map/tiles/%d-%d.png", set, tile);
        SDL_Surface * img = IMG_Load(path);
        if (img)
        {
            SDL_Surface * c = SDL_ConvertSurfaceFormat(img, SDL_PIXELFORMAT_ARGB8888, 0);
            SDL_FreeSurface(img);
            if (c && c->w == PTW && c->h == PTH && (painted[i][tile] = malloc(PTW * PTH * 4)))
                for (int y = 0; y < PTH; y++)
                    memcpy(painted[i][tile] + y * PTW, (uint8_t *)c->pixels + y * c->pitch, PTW * 4);
            else
                fprintf(stderr, "paintmap: %s isn't %d x %d\n", path, PTW, PTH);
            SDL_FreeSurface(c);
        }
    }
    return painted[i][tile];
}

static uint16_t wrap_sec(uint16_t s)
{
    if (s & 64)
        s = (s & 32) ? 0 : 63;
    return s;
}

#define PW 320
#define PH 200
static uint8_t page_kind[PH][PW], smooth_kind[PH][PW];
static uint8_t    grain_kind[PH][PW];   /* a grain kind's pixels, kept out of the ground */
static uint32_t * page_painted[PH][PW]; /* the painted tile a pixel still shows, if it has one */
/* 1 where a page pixel and the eight round it are all ground of one kind: paint_ground's blend
   there is that kind's own texture, so compose_rows takes it straight (the same pixels, sooner) */
static uint8_t page_uniform[PH][PW];

/* fade_page's fade on a painted colour: each part scaled, and some of the faded green added
   to blue, which gives night its blue-green */
static inline void fade(float * r, float * g, float * b)
{
    *r *= fade_r;
    *g *= fade_g;
    *b = *b * fade_b + *g * fade_gb;
}

static inline void put(uint32_t * o, float r, float g, float b)
{
    int ir = r > 255 ? 255 : (int)r, ig = g > 255 ? 255 : (int)g, ib = b > 255 ? 255 : (int)b;
    *o     = 0xff000000u | (uint32_t)ir << 16 | (uint32_t)ig << 8 | (uint32_t)ib;
}

/* one output pixel of ground at texture place (tx, ty): the textures of the ground around it, by
   how much of each is near (a tent a game pixel and a half wide), over the game's own where the
   ground meets something kept */
static void paint_ground(uint32_t * o, int gx, int gy, float fx, float fy, int tx, int ty, int pw,
                         int ph, const float * tint)
{
    float share[MAX_KINDS + 1] = {0}, total = 0;
    int   uniform = 1, k0 = smooth_kind[gy][gx];
    for (int yy = (int)(fy - 1.5f + 1); yy <= (int)(fy + 1.5f); yy++)
        for (int xx = (int)(fx - 1.5f + 1); xx <= (int)(fx + 1.5f); xx++)
        {
            if (yy < 0 || yy >= ph || xx < 0 || xx >= pw)
                continue;
            float wx = 1 - (xx > fx ? xx - fx : fx - xx) / 1.5f;
            float wy = 1 - (yy > fy ? yy - fy : fy - yy) / 1.5f;
            if (wx <= 0 || wy <= 0)
                continue;
            int k = smooth_kind[yy][xx];
            if (k != k0)
                uniform = 0;
            share[k == NONE ? MAX_KINDS : k] += wx * wy;
            total += wx * wy;
        }
    float r = 0, g = 0, b = 0;
    if (uniform)
    {
        uint32_t c = tex[base[k0]][ty * TEX + tx];
        r          = ((c >> 16) & 255) * tint[k0];
        g          = ((c >> 8) & 255) * tint[k0];
        b          = (c & 255) * tint[k0];
        fade(&r, &g, &b);
    }
    else
    {
        float ground = total - share[MAX_KINDS];
        for (int k = 0; k < nkinds; k++)
            if (share[k] > 0)
            {
                uint32_t c = tex[base[k]][ty * TEX + tx];
                float    f = share[k] / ground;
                r += ((c >> 16) & 255) * tint[k] * f;
                g += ((c >> 8) & 255) * tint[k] * f;
                b += (c & 255) * tint[k] * f;
            }
        fade(&r, &g, &b);
        /* where the ground meets something kept, fade into the game's own pixels */
        float a = ground / total;
        a       = a < 0.5f ? 0 : (a - 0.5f) * 2;
        a       = a * a * (3 - 2 * a);
        r       = r * a + ((*o >> 16) & 255) * (1 - a);
        g       = g * a + ((*o >> 8) & 255) * (1 - a);
        b       = b * a + (*o & 255) * (1 - a);
    }
    put(o, r, g, b);
}

/* the page being shown or drawn on, if s is one of the map's pages */
static struct fpage * map_page(SDL_Surface * s)
{
    if (fp_viewing && fp_viewing->ri_page->BitMap->Surface == s)
        return fp_viewing;
    if (fp_drawing && fp_drawing->ri_page->BitMap->Surface == s)
        return fp_drawing;
    return NULL;
}

/* each page pixel's kind: NONE unless it still shows its tile's own pixel; and the painting of
   its tile, where it has one */
static void classify_page(SDL_Surface * s, int pw, int ph, int ox, int oy)
{
    for (int py = 0; py < ph; py++)
    {
        const uint8_t * p  = (const uint8_t *)s->pixels + py * s->pitch;
        int             wy = oy + py;
        uint16_t        ty = (uint16_t)(wy >> 5) & 0x7fff;
        int16_t         ys = (int16_t)((ty >> 3) - yreg);
        if (ys < 0)
            ys = 0;
        if (ys > 31)
            ys = 31;
        for (int px = 0; px < pw; px++)
        {
            int      wx  = ox + px;
            uint16_t tx  = (uint16_t)(wx >> 4) & 0x07ff;
            uint16_t xs  = wrap_sec((uint16_t)((tx >> 4) - xreg)) + xreg;
            int      sec = map_mem[(xs + (ys << 7)) & 0x0fff];
            int      t   = sector_mem[(sec << 7) + ((ty & 7) << 4) + (tx & 15)];
            int      sl = t >> 6, n = t & 63;
            const uint8_t * tp = (const uint8_t *)sets[sl].surface->pixels +
                                 (n * 32 + (wy & 31)) * sets[sl].surface->pitch;
            int shows            = p[px] == tp[wx & 15];
            page_painted[py][px] = shows ? painted_tile(sets[sl].set, n) : NULL;
            page_kind[py][px]    = !shows                  ? NONE
                                   : page_painted[py][px] ? sets[sl].under[n][wy & 31][wx & 15]
                                                          : sets[sl].kind[n][wy & 31][wx & 15];
            grain_kind[py][px]   = NONE;
            if (page_kind[py][px] != NONE && grain[page_kind[py][px]])
            {
                grain_kind[py][px] = page_kind[py][px];
                page_kind[py][px]  = NONE;
            }
        }
    }
}

/* each ground pixel's kind in smooth_kind: the commonest kind of ground among the 5 x 5 page
   pixels round it (page_kind), for rows y0 to y1 of a page pw x ph (size) */
static void commonest_rows(void * p, int y0, int y1)
{
    const int * size = p;
    int         pw = size[0], ph = size[1];
    for (int y = y0; y < y1; y++)
        for (int x = 0; x < pw; x++)
        {
            if (page_kind[y][x] == NONE)
                continue;
            int n[MAX_KINDS] = {0};
            for (int yy = y < 2 ? 0 : y - 2; yy <= y + 2 && yy < ph; yy++)
                for (int xx = x < 2 ? 0 : x - 2; xx <= x + 2 && xx < pw; xx++)
                    if (page_kind[yy][xx] != NONE)
                        n[page_kind[yy][xx]]++;
            int best = page_kind[y][x];
            for (int k = 0; k < nkinds; k++)
                if (n[k] > n[best])
                    best = k;
            smooth_kind[y][x] = (uint8_t)best;
        }
}

/* page_uniform for rows y0 to y1: smooth_kind the same, and not NONE, over the 3 x 3 round each
   pixel (as far as the page goes) */
static void uniform_rows(void * p, int y0, int y1)
{
    const int * size = p;
    int         pw = size[0], ph = size[1];
    for (int y = y0; y < y1; y++)
        for (int x = 0; x < pw; x++)
        {
            int k = smooth_kind[y][x], u = k != NONE;
            for (int yy = y - 1; u && yy <= y + 1; yy++)
                for (int xx = x - 1; u && xx <= x + 1; xx++)
                    if (yy >= 0 && yy < ph && xx >= 0 && xx < pw && smooth_kind[yy][xx] != k)
                        u = 0;
            page_uniform[y][x] = (uint8_t)u;
        }
}

/* a lone pixel among ground of one kind (a fleck in the grass) is that ground too; then each
   ground pixel takes the commonest kind of ground around it, as maptiles.swift does: into
   smooth_kind */
static void smooth_kinds(int pw, int ph)
{
    for (int pass = 0; pass < 2; pass++)
    {
        memcpy(smooth_kind, page_kind, sizeof(page_kind));
        for (int y = 1; y < ph - 1; y++)
            for (int x = 1; x < pw - 1; x++)
            {
                uint8_t a = smooth_kind[y][x - 1], b = smooth_kind[y][x + 1],
                        c = smooth_kind[y - 1][x], d = smooth_kind[y + 1][x];
                uint8_t m = (a == b || a == c || a == d) ? a : (b == c || b == d) ? b : NONE;
                if (m != NONE && m != smooth_kind[y][x] &&
                    (a == m) + (b == m) + (c == m) + (d == m) >= 3)
                    page_kind[y][x] = m;
            }
    }
    memcpy(smooth_kind, page_kind, sizeof(page_kind));
    int size[2] = {pw, ph};
    par_rows(ph, commonest_rows, size); /* bands of rows on every core (par.c) */
    par_rows(ph, uniform_rows, size);
}

/* each kind's colour by day: as painted, but a kind drawn with another's texture is as much
   darker than that kind as its own colour is (a building's shadow on the grass). The night fade
   comes after, as fade_page does to the game's colours */
static void kind_tints(float * tint)
{
    for (int k = 0; k < nkinds; k++)
    {
        tint[k] = 1;
        if (base[k] == k)
            continue;
        const SDL_Color *pa = NULL, *pb = NULL;
        int              ia = main_colour(k, &pa), ib = main_colour(base[k], &pb);
        if (!pa || !pb)
            continue;
        SDL_Color a = pa[ia], b = pb[ib];
        tint[k] = (30 * a.r + 59 * a.g + 11 * a.b + 800.0f) / (30 * b.r + 59 * b.g + 11 * b.b + 800.0f);
    }
}

/* a grain kind's pixel: the game's own colour (already smoothed and faded), lighter and darker
   as its texture is about its mean brightness there, so it takes the texture's cracks and grain
   but keeps its brightness and its crisp edges. Where its hue is far from the texture's, up to
   half of it goes over to the texture's own, so a 1987 navy shadow face reads as that rock in
   shade, not as paint; near it (wood on boards) it keeps its own, so it still meets the painted
   tiles drawn against it. The +32 lets black take grain */
static void paint_grain(uint32_t * o, int k, int tx, int ty)
{
    int      b  = base[k];
    uint32_t t  = tex[b][ty * TEX + tx];
    float    lo = lum(*o), lt = lum(t);
    float    f   = tex_mean[b] > 0 ? lt / tex_mean[b] : 1;
    float    sum = (float)(((*o >> 16) & 255) + ((*o >> 8) & 255) + (*o & 255)), far = 0;
    for (int i = 0; i < 3; i++)
        far += sum > 0 ? fabsf(((*o >> (16 - 8 * i)) & 255) / sum - tex_hue[b][i]) : 1;
    float w = (far - 0.3f) * 2.5f; /* how much goes over: none at 0.3 apart, half by 0.5 */
    w       = w < 0 ? 0 : w > 0.5f ? 0.5f : w;
    float c[3];
    for (int i = 0; i < 3; i++)
    {
        float game = (((*o >> (16 - 8 * i)) & 255) + 32) * f - 32;
        float rock =
            tex_mean[b] > 0 ? ((t >> (16 - 8 * i)) & 255) * (lo + 32) / tex_mean[b] - 32 : game;
        c[i] = game + (rock - game) * w;
        if (c[i] < 0)
            c[i] = 0;
    }
    put(o, c[0], c[1], c[2]);
}

/* a painted tile's pixel over an output pixel, where the page still shows that tile */
static void paint_tile(uint32_t * o, const uint32_t * pt, int wx, int wy)
{
    uint32_t c = pt[(wy & (PTH - 1)) * PTW + (wx & (PTW - 1))];
    float    a = (c >> 24) / 255.0f;
    if (a > 0)
    {
        float r = (c >> 16) & 255, g = (c >> 8) & 255, b = c & 255;
        fade(&r, &g, &b);
        put(o,
            r * a + ((*o >> 16) & 255) * (1 - a),
            g * a + ((*o >> 8) & 255) * (1 - a),
            b * a + (*o & 255) * (1 - a));
    }
}

struct compose_job
{
    const SDL_Rect * sr;
    uint32_t *       out;
    int              Z, ox, oy, pw, ph;
    float            tint[MAX_KINDS];
};

static void compose_rows(void * p, int y0, int y1);

void paintmap_compose(SDL_Surface * s, const SDL_Rect * sr, uint32_t * out, int Z)
{
    if (!paintmap_enabled || Z != 4)
        return;
    if (!loaded)
        load();
    if (failed || region_num > 9 || new_region < NO_REGION)
        return;
    /* the page shows the map (bigdraw) or the inventory, not the scenery: a pixel left in its
       tile's colour there is chance */
    if (viewstatus == 1 || viewstatus == 4)
        return;

    struct fpage * page = map_page(s);
    if (!page || s->format->BytesPerPixel != 1)
        return;

    for (int i = 0; i < 4; i++)
    {
        if (!image_surface[i])
            return;
        if (sets[i].surface != image_surface[i] || sets[i].set != current_loads.image[i])
            sort_set(i);
    }

    int pw = s->w < PW ? s->w : PW, ph = s->h < PH ? s->h : PH;
    if (pw > 19 * 16)
        pw = 19 * 16;
    if (ph > 6 * 32)
        ph = 6 * 32;
    int ox = page->isv_x * 16, oy = page->isv_y * 32;
    classify_page(s, pw, ph, ox, oy);
    smooth_kinds(pw, ph);
    float tint[MAX_KINDS];
    kind_tints(tint);

    /* each output pixel: the painted ground, if it is ground; then a painted tile over it, where
       the page still shows a tile that has one. Each row from the tables above alone: bands of
       rows on every core (par.c) */
    struct compose_job job = {sr, out, Z, ox, oy, pw, ph, {0}};
    memcpy(job.tint, tint, sizeof tint);
    par_rows(sr->h * Z, compose_rows, &job);
}

static void compose_rows(void * p, int y0, int y1)
{
    const struct compose_job * j   = p;
    const SDL_Rect *           sr  = j->sr;
    uint32_t *                 out = j->out;
    int                        Z = j->Z, ox = j->ox, oy = j->oy, pw = j->pw, ph = j->ph;
    const float *              tint = j->tint;
    int                        W    = sr->w * Z;
    for (int y = y0; y < y1; y++)
    {
        float fy = (y + 0.5f) / Z - 0.5f + sr->y;
        int   gy = (int)(fy + 0.5f);
        if (gy < 0 || gy >= ph)
            continue;
        int wy = (oy + sr->y) * Z + y; /* in the world, at Z to a game pixel */
        for (int x = 0; x < W; x++)
        {
            float fx = (x + 0.5f) / Z - 0.5f + sr->x;
            int   gx = (int)(fx + 0.5f);
            if (gx < 0 || gx >= pw)
                continue;
            int        wx = (ox + sr->x) * Z + x;
            uint32_t * o  = &out[y * W + x];
            if (page_uniform[gy][gx]) /* paint_ground's uniform case, without its 3 x 3 weights */
            {
                int k = smooth_kind[gy][gx];
                /* a kind drawn with another's texture (a>b) reads that one's, as paint_ground
                   does: its own tex[] is never filled, so tex[k] painted it black */
                uint32_t c = tex[base[k]][(wy & (TEX - 1)) * TEX + (wx & (TEX - 1))];
                float    r = ((c >> 16) & 255) * tint[k], g = ((c >> 8) & 255) * tint[k],
                         b = (c & 255) * tint[k];
                fade(&r, &g, &b);
                put(o, r, g, b);
            }
            else if (smooth_kind[gy][gx] != NONE)
                paint_ground(o, gx, gy, fx, fy, wx & (TEX - 1), wy & (TEX - 1), pw, ph, tint);
            else if (grain_kind[gy][gx] != NONE)
                paint_grain(o, grain_kind[gy][gx], wx & (TEX - 1), wy & (TEX - 1));
            if (page_painted[gy][gx])
                paint_tile(o, page_painted[gy][gx], wx, wy);
        }
    }
}
