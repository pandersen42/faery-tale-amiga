// packframes.c - turns a generated sheet back into game frames
//
// Reads a sheet painted from a seed image (see seedsheet.c and
// CHARACTER-PROMPTS.md): the same grid as the seed, scaled up, on white. Each
// cell is cut out, its white ground made transparent and the grey shadow under
// the feet made a translucent black. It is then fitted to the original frame
// it replaces: one scale for the whole sheet, so the figure keeps its size,
// with the feet placed where the original's feet are and the head and body
// centred where the original's are, so the animation stays in step.
//
// Writes a vertical strip of frames, (frame width x zoom) by (frame height x
// zoom) each, RGBA, and a preview: each original frame enlarged beside its
// replacement, on grey.
//
// Not part of the game build. From the repo root:
//   gcc -O2 $(sdl2-config --cflags) utility/sprites/packframes.c $(sdl2-config --libs) -lSDL2_image -lm -o /tmp/packframes
//   /tmp/packframes <painted.png> <original sheet.png> <frame w> <frame h> <first> <count> \
//                   <columns> <seed zoom> <seed gutter> <out zoom> <strip.png> <preview.png> [--glow]
//                   [--scale=S] [--pale] [--float]
// --scale=S uses that scale instead of measuring one: for a sheet of crouching or
// lunging poses, give the scale printed for the same figure's walk, so it keeps
// its size.
// --pale is for a pale figure (bare bone, white cloth): its larger highlights are
// near-white too, so an enclosed patch counts as paper only when it is as white
// as the ground, and only a grey with no warmth at all under the feet is shadow.
// --float is for things that hover over a shadow of their own (the spell's cubes
// and pyramids): the original's black shadow sits a few rows above the frame's
// foot, so leave out its black pixels wherever they are, and the painted shape
// is placed and measured against the original's shape, not its shadow.
// For Julian walking south, painted from a seed made with zoom 8 and gutter 96:
//   /tmp/packframes julian-south-painted.png assets/shape_0_Julian_16x32_x67.png 16 32 0 8 4 8 96 8 \
//                   assets/hires/julian_south.png preview.png

#include <SDL.h>
#include <SDL_image.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    float r, g, b, a; /* premultiplied */
} px4;

static uint32_t get32(SDL_Surface * s, int x, int y)
{
    return ((uint32_t *)((uint8_t *)s->pixels + y * s->pitch))[x];
}

/* the figure's extent in an image: top of the head, bottom of the feet, and the
   middle of the head and body (the upper 40%), which the legs do not swing */
typedef struct
{
    int   top, bottom;
    float centre;
} extent;

static extent measure(const uint8_t * solid, int w, int h)
{
    extent e = {h, -1, w / 2.0f};
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            if (solid[y * w + x])
            {
                if (y < e.top)
                    e.top = y;
                if (y > e.bottom)
                    e.bottom = y;
            }
    if (e.bottom < 0)
        return e;
    int    upper = e.top + (e.bottom - e.top) * 2 / 5;
    double sum = 0;
    int    n   = 0;
    for (int y = e.top; y <= upper; y++)
        for (int x = 0; x < w; x++)
            if (solid[y * w + x])
            {
                sum += x;
                n++;
            }
    e.centre = n ? (float)(sum / n) + 0.5f : w / 2.0f;
    return e;
}

int main(int argc, char ** argv)
{
    /* --glow: the items are white inside (a magic bolt's core), so keep enclosed
       near-white and pale grey as paint, not paper or shadow */
    int   glow = 0, pale = 0, floating = 0, bad = argc < 13;
    float fixed = 0;
    for (int i = 13; i < argc; i++)
        if (!strcmp(argv[i], "--glow"))
            glow = 1;
        else if (!strcmp(argv[i], "--pale"))
            pale = 1;
        else if (!strcmp(argv[i], "--float"))
            floating = 1;
        else if (!strncmp(argv[i], "--scale=", 8) && (fixed = strtof(argv[i] + 8, NULL)) > 0)
            ;
        else
            bad = 1;
    if (bad)
    {
        fprintf(stderr,
                "usage: %s painted.png original.png frame_w frame_h first count columns seed_zoom "
                "seed_gutter out_zoom strip.png preview.png [--glow] [--scale=S] [--pale] [--float]\n",
                argv[0]);
        return 1;
    }
    SDL_Surface * pr = IMG_Load(argv[1]);
    SDL_Surface * orr = IMG_Load(argv[2]);
    if (!pr || !orr)
    {
        fprintf(stderr, "cannot read: %s\n", IMG_GetError());
        return 1;
    }
    SDL_Surface * paint = SDL_ConvertSurfaceFormat(pr, SDL_PIXELFORMAT_ARGB8888, 0);
    SDL_Surface * orig  = SDL_ConvertSurfaceFormat(orr, SDL_PIXELFORMAT_ARGB8888, 0);
    int fw = atoi(argv[3]), fh = atoi(argv[4]), first = atoi(argv[5]), n = atoi(argv[6]);
    int cols = atoi(argv[7]), sz = atoi(argv[8]), sg = atoi(argv[9]), Z = atoi(argv[10]);
    if (fw <= 0 || fh <= 0 || n <= 0 || cols <= 0 || sz <= 0 || sg < 0 || Z <= 0 ||
        (first + n) * fh > orig->h)
    {
        fprintf(stderr, "bad arguments\n");
        return 1;
    }
    int   rows  = (n + cols - 1) / cols;
    int   seedW = cols * fw * sz + (cols + 1) * sg, seedH = rows * fh * sz + (rows + 1) * sg;
    float kx = (float)paint->w / seedW, ky = (float)paint->h / seedH;
    printf("painted %d x %d, seed %d x %d: scale %.3f x %.3f\n", paint->w, paint->h, seedW, seedH,
           kx, ky);
    if (fabsf(kx - ky) > 0.03f * kx)
        printf("warning: the painting's proportions differ from the seed's\n");

    int      cw = (int)((fw * sz + sg) * kx), ch = (int)((fh * sz + sg) * ky); /* cell + gutter */
    px4 **   cut = calloc(n, sizeof(px4 *));
    extent * pe  = calloc(n, sizeof(extent));
    extent * oe  = calloc(n, sizeof(extent));

    for (int k = 0; k < n; k++)
    {
        /* the cell, widened by half a gutter each side */
        int x0 = (int)((sg / 2 + (k % cols) * (fw * sz + sg)) * kx);
        int y0 = (int)((sg / 2 + (k / cols) * (fh * sz + sg)) * ky);
        px4 *     c      = calloc((size_t)cw * ch, sizeof(px4));
        uint8_t * ground = calloc((size_t)cw * ch, 1);
        float *   dark   = calloc((size_t)cw * ch, sizeof(float));
        for (int y = 0; y < ch; y++)
            for (int x = 0; x < cw; x++)
            {
                int      sx = x0 + x, sy = y0 + y;
                uint32_t p  = (sx < paint->w && sy < paint->h) ? get32(paint, sx, sy) : 0xffffffff;
                float    r = ((p >> 16) & 255) / 255.0f, g = ((p >> 8) & 255) / 255.0f,
                      b = (p & 255) / 255.0f;
                c[y * cw + x]    = (px4){r, g, b, 1};
                dark[y * cw + x] = 1 - fminf(r, fminf(g, b));
            }
        /* the white ground: near-white reached from the cell's edges */
        int * stack = malloc(sizeof(int) * cw * ch * 4);
        int   sp    = 0;
        for (int x = 0; x < cw; x++)
        {
            stack[sp++] = x;
            stack[sp++] = (ch - 1) * cw + x;
        }
        for (int y = 0; y < ch; y++)
        {
            stack[sp++] = y * cw;
            stack[sp++] = y * cw + cw - 1;
        }
        while (sp)
        {
            int i = stack[--sp];
            if (ground[i] || dark[i] > 0.12f)
                continue;
            ground[i] = 1;
            int x = i % cw, y = i / cw;
            if (x > 0)
                stack[sp++] = i - 1;
            if (x < cw - 1)
                stack[sp++] = i + 1;
            if (y > 0)
                stack[sp++] = i - cw;
            if (y < ch - 1)
                stack[sp++] = i + cw;
        }
        /* and enclosed paper: a near-white patch too large to be a highlight,
           such as the gap between the legs */
        if (!glow)
        {
            uint8_t * seen  = malloc((size_t)cw * ch);
            int *     patch = malloc(sizeof(int) * cw * ch);
            memcpy(seen, ground, (size_t)cw * ch);
            for (int start = 0; start < cw * ch; start++)
            {
                if (seen[start] || dark[start] > 0.12f)
                    continue;
                int np = 0, qp = 0;
                stack[qp++] = start;
                seen[start] = 1;
                while (qp)
                {
                    int i       = stack[--qp];
                    patch[np++] = i;
                    int x = i % cw, y = i / cw;
                    int nb[4] = {x > 0 ? i - 1 : -1, x < cw - 1 ? i + 1 : -1, y > 0 ? i - cw : -1,
                                 y < ch - 1 ? i + cw : -1};
                    for (int m = 0; m < 4; m++)
                        if (nb[m] >= 0 && !seen[nb[m]] && dark[nb[m]] <= 0.12f)
                        {
                            seen[nb[m]]  = 1;
                            stack[qp++] = nb[m];
                        }
                }
                double mean = 0;
                for (int j = 0; j < np; j++)
                    mean += dark[patch[j]];
                mean /= np;
                if ((np > 150 && !pale) || (np > 20 && mean < 0.04))
                    for (int j = 0; j < np; j++)
                        ground[patch[j]] = 1;
            }
            free(patch);
            free(seen);
        }
        free(stack);

        /* the figure (not ground) and, within it, the shadow: pale grey with
           hardly any colour, in the lowest part of the figure */
        uint8_t * solid = calloc((size_t)cw * ch, 1);
        for (int i = 0; i < cw * ch; i++)
            solid[i] = !ground[i];
        extent    all    = measure(solid, cw, ch);
        uint8_t * shadow = calloc((size_t)cw * ch, 1);
        int       foot   = all.bottom - (all.bottom - all.top) / 8;
        for (int y = foot; y <= all.bottom && y >= 0 && !glow; y++)
            for (int x = 0; x < cw; x++)
            {
                int i = y * cw + x;
                if (ground[i])
                    continue;
                px4   q   = c[i];
                float mx  = fmaxf(q.r, fmaxf(q.g, q.b)), mn = fminf(q.r, fminf(q.g, q.b));
                float lum = 0.3f * q.r + 0.59f * q.g + 0.11f * q.b;
                if (mx - mn < (pale ? 0.05f : 0.10f) && lum > 0.25f)
                    shadow[i] = 1;
            }
        /* a tall soft shadow (the spiders') reaches above that band: grow the shadow up
           into the pale grey joined to it, in the lower half of the figure, or its top
           rows stay as opaque pale paint and show as a white slab on a dark floor */
        for (int grew = 1, half = (all.top + all.bottom) / 2; grew && !glow;)
        {
            grew = 0;
            for (int y = all.bottom - 1; y >= half && y >= 0; y--)
                for (int x = 0; x < cw; x++)
                {
                    int i = y * cw + x;
                    if (shadow[i] || ground[i] || !shadow[i + cw])
                        continue;
                    px4   q   = c[i];
                    float mx  = fmaxf(q.r, fmaxf(q.g, q.b)), mn = fminf(q.r, fminf(q.g, q.b));
                    float lum = 0.3f * q.r + 0.59f * q.g + 0.11f * q.b;
                    if (mx - mn < (pale ? 0.05f : 0.16f) && lum > 0.35f)
                        shadow[i] = grew = 1;
                }
        }

        for (int i = 0; i < cw * ch; i++)
        {
            if (ground[i])
                c[i] = (px4){0, 0, 0, 0};
            else if (shadow[i])
            {
                /* black, as light as the grey was: a translucent shadow */
                float a = fminf(1, dark[i] * 1.6f) * 0.7f;
                c[i]    = (px4){0, 0, 0, a};
            }
            else
            {
                /* a pale edge pixel next to the ground: part paint, part paper */
                int x = i % cw, y = i / cw, edge = 0;
                if (x > 0 && ground[i - 1])
                    edge = 1;
                if (x < cw - 1 && ground[i + 1])
                    edge = 1;
                if (y > 0 && ground[i - cw])
                    edge = 1;
                if (y < ch - 1 && ground[i + cw])
                    edge = 1;
                if (edge && dark[i] < 0.4f)
                {
                    float a = dark[i] / 0.4f;
                    px4   q = c[i];
                    /* take the white out: colour = (seen - (1 - a)) / a, premultiplied */
                    c[i] = (px4){fmaxf(0, q.r - (1 - a)), fmaxf(0, q.g - (1 - a)),
                                 fmaxf(0, q.b - (1 - a)), a};
                }
            }
        }
        for (int i = 0; i < cw * ch; i++)
            solid[i] = !ground[i] && !shadow[i];
        pe[k]  = measure(solid, cw, ch);
        cut[k] = c;
        free(solid);
        free(shadow);
        free(ground);
        free(dark);

        /* the original frame: drawn pixels, without the black shadow on its last rows */
        uint8_t * os = calloc((size_t)fw * fh, 1);
        for (int y = 0; y < fh; y++)
            for (int x = 0; x < fw; x++)
            {
                uint32_t p = get32(orig, x, (first + k) * fh + y);
                if ((p >> 24) && !((floating || y >= fh - 4) && (p & 0xffffff) == 0))
                    os[y * fw + x] = 1;
            }
        oe[k] = measure(os, fw, fh);
        free(os);
        if (pe[k].bottom < 0 || oe[k].bottom < 0)
        {
            fprintf(stderr, "frame %d: nothing found\n", k);
            return 1;
        }
    }

    /* one scale for the sheet: the median of each frame's height ratio */
    float * ratio = malloc(sizeof(float) * n);
    for (int k = 0; k < n; k++)
        ratio[k] = (float)((oe[k].bottom - oe[k].top + 1) * Z) / (pe[k].bottom - pe[k].top + 1);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (ratio[j] < ratio[i])
            {
                float t  = ratio[i];
                ratio[i] = ratio[j];
                ratio[j] = t;
            }
    float s = fixed > 0 ? fixed : ratio[n / 2];
    printf("scale %.4f%s (frames range %.4f to %.4f)\n", s, fixed > 0 ? ", given" : "", ratio[0],
           ratio[n - 1]);

    int           OW = fw * Z, OH = fh * Z;
    SDL_Surface * strip =
        SDL_CreateRGBSurfaceWithFormat(0, OW, OH * n, 32, SDL_PIXELFORMAT_ARGB8888);
    SDL_FillRect(strip, NULL, 0);
    int           gap = 8;
    SDL_Surface * prev =
        SDL_CreateRGBSurfaceWithFormat(0, n * (OW * 2 + gap * 3), OH + gap * 2, 32,
                                       SDL_PIXELFORMAT_ARGB8888);
    SDL_FillRect(prev, NULL, 0xff707070);

    for (int k = 0; k < n; k++)
    {
        /* where a painted pixel lands: feet on the original's feet, the upper
           body's middle on the original's */
        float ax = oe[k].centre * Z - pe[k].centre * s;
        float ay = (oe[k].bottom + 1) * Z - (pe[k].bottom + 1) * s;
        printf("frame %d: original feet %d, centre %.1f; placed at %.1f, %.1f\n", k, oe[k].bottom,
               oe[k].centre, ax, ay);
        for (int y = 0; y < OH; y++)
            for (int x = 0; x < OW; x++)
            {
                /* average the painted pixels this output pixel covers */
                float sx0 = (x - ax) / s, sx1 = (x + 1 - ax) / s;
                float sy0 = (y - ay) / s, sy1 = (y + 1 - ay) / s;
                px4   acc = {0, 0, 0, 0};
                int   cnt = 0;
                for (int py = (int)floorf(sy0); py < (int)ceilf(sy1); py++)
                    for (int qx = (int)floorf(sx0); qx < (int)ceilf(sx1); qx++)
                    {
                        cnt++;
                        if (qx < 0 || py < 0 || qx >= cw || py >= ch)
                            continue;
                        px4 q = cut[k][py * cw + qx];
                        acc.r += q.r;
                        acc.g += q.g;
                        acc.b += q.b;
                        acc.a += q.a;
                    }
                if (!cnt || acc.a <= 0)
                    continue;
                float a = acc.a / cnt;
                /* un-premultiply */
                uint32_t r = (uint32_t)fminf(255, acc.r / acc.a * 255 + 0.5f);
                uint32_t g = (uint32_t)fminf(255, acc.g / acc.a * 255 + 0.5f);
                uint32_t b = (uint32_t)fminf(255, acc.b / acc.a * 255 + 0.5f);
                uint32_t A = (uint32_t)fminf(255, a * 255 + 0.5f);
                ((uint32_t *)((uint8_t *)strip->pixels + (k * OH + y) * strip->pitch))[x] =
                    A << 24 | r << 16 | g << 8 | b;
            }
        /* the preview: original (nearest) then new, composited on grey */
        int bx = k * (OW * 2 + gap * 3) + gap;
        for (int y = 0; y < OH; y++)
        {
            uint32_t * row = (uint32_t *)((uint8_t *)prev->pixels + (gap + y) * prev->pitch);
            for (int x = 0; x < OW; x++)
            {
                uint32_t p = get32(orig, x / Z, (first + k) * fh + y / Z);
                if (p >> 24)
                    row[bx + x] = p | 0xff000000;
                uint32_t q = get32(strip, x, k * OH + y);
                float    a = (q >> 24) / 255.0f;
                uint32_t o = 0xff000000;
                for (int sh = 0; sh <= 16; sh += 8)
                    o |= (uint32_t)(((q >> sh) & 255) * a + 0x70 * (1 - a)) << sh;
                row[bx + OW + gap + x] = o;
            }
        }
        free(cut[k]);
    }
    if (IMG_SavePNG(strip, argv[11]) || IMG_SavePNG(prev, argv[12]))
    {
        fprintf(stderr, "cannot write: %s\n", IMG_GetError());
        return 1;
    }
    printf("wrote %s (%d x %d) and %s\n", argv[11], OW, OH * n, argv[12]);
    return 0;
}
