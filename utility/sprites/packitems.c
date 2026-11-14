// packitems.c - turns painted objects into painted frames for the objects sheet
//
// Reads, on standard input, one line per painted object:
//     name|frame|part|painting.png
// where part is full, top or bottom: many object frames hold two small items,
// or none: the frame is left empty, for a figure painted into the map instead
// (the king, who is part of the throne's tiles), and painting may be -.
// one in each half, and the game shows each half on its own (fmain.c). Each
// painting is one item on white, as made by paintitems.sh. Its white ground
// is cut away and the item fitted, keeping its proportions, into the box the
// original item fills in its frame (or half-frame): centred across it and
// standing on its bottom. A soft shadow is added below and to the left, as the
// originals have, kept inside the item's half.
//
// Writes a vertical strip of frames first .. first+count-1, zoom times the
// sheet's frames, RGBA: the frames hires.c draws in place of the originals. A
// frame with no painted item keeps its original pixels, enlarged. Also writes
// a preview: each item's original enlarged above its painted frame, on grey.
//
// Not part of the game build. From the repo root:
//   gcc -O2 $(sdl2-config --cflags) utility/sprites/packitems.c $(sdl2-config --libs) -lSDL2_image -lm -o /tmp/packitems
//   /tmp/packitems assets/shape_3_Objects_16x16_x116.png <first> <count> <zoom> <strip.png> <preview.png> [frame height] < list
// (packfigures.sh uses it for the standing characters' sheets, 32 high)

#include <SDL.h>
#include <SDL_image.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int FW = 16, FH = 16; /* the sheet's frames: its width, and 16 high unless told */

typedef struct
{
    float r, g, b, a; /* premultiplied */
} px4;

static uint32_t get32(SDL_Surface * s, int x, int y)
{
    return ((uint32_t *)((uint8_t *)s->pixels + y * s->pitch))[x];
}

static void put32(SDL_Surface * s, int x, int y, uint32_t p)
{
    ((uint32_t *)((uint8_t *)s->pixels + y * s->pitch))[x] = p;
}

/* cut the white ground away from a painting of one item: premultiplied pixels */
static px4 * cut_out(SDL_Surface * paint)
{
    int       w = paint->w, h = paint->h, n = w * h;
    px4 *     c      = calloc(n, sizeof(px4));
    float *   dark   = calloc(n, sizeof(float));
    uint8_t * ground = calloc(n, 1);
    int *     stack  = malloc(sizeof(int) * n * 4);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
        {
            uint32_t p = get32(paint, x, y);
            float r = ((p >> 16) & 255) / 255.0f, g = ((p >> 8) & 255) / 255.0f, b = (p & 255) / 255.0f;
            c[y * w + x]    = (px4){r, g, b, 1};
            dark[y * w + x] = 1 - fminf(r, fminf(g, b));
        }
    /* near-white reached from the edges */
    int sp = 0;
    for (int x = 0; x < w; x++)
    {
        stack[sp++] = x;
        stack[sp++] = (h - 1) * w + x;
    }
    for (int y = 0; y < h; y++)
    {
        stack[sp++] = y * w;
        stack[sp++] = y * w + w - 1;
    }
    while (sp)
    {
        int i = stack[--sp];
        if (ground[i] || dark[i] > 0.12f)
            continue;
        ground[i] = 1;
        int x = i % w, y = i / w;
        if (x > 0)
            stack[sp++] = i - 1;
        if (x < w - 1)
            stack[sp++] = i + 1;
        if (y > 0)
            stack[sp++] = i - w;
        if (y < h - 1)
            stack[sp++] = i + w;
    }
    /* and enclosed paper, such as the hole in a key's bow: a large patch of
       pure white, too large and too white to be a highlight */
    uint8_t * seen  = malloc(n);
    int *     patch = malloc(sizeof(int) * n);
    memcpy(seen, ground, n);
    for (int start = 0; start < n; start++)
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
            int x = i % w, y = i / w;
            int nb[4] = {x > 0 ? i - 1 : -1, x < w - 1 ? i + 1 : -1, y > 0 ? i - w : -1,
                         y < h - 1 ? i + w : -1};
            for (int m = 0; m < 4; m++)
                if (nb[m] >= 0 && !seen[nb[m]] && dark[nb[m]] <= 0.12f)
                {
                    seen[nb[m]] = 1;
                    stack[qp++] = nb[m];
                }
        }
        double mean = 0;
        for (int j = 0; j < np; j++)
            mean += dark[patch[j]];
        mean /= np;
        if (np > 150 && mean < 0.03)
            for (int j = 0; j < np; j++)
                ground[patch[j]] = 1;
    }
    free(patch);
    free(seen);
    free(stack);
    for (int i = 0; i < n; i++)
    {
        if (ground[i])
        {
            c[i] = (px4){0, 0, 0, 0};
            continue;
        }
        /* a pale edge pixel next to the ground: part paint, part paper */
        int x = i % w, y = i / w;
        int edge = (x > 0 && ground[i - 1]) || (x < w - 1 && ground[i + 1]) ||
                   (y > 0 && ground[i - w]) || (y < h - 1 && ground[i + w]);
        if (edge && dark[i] < 0.4f)
        {
            float a = dark[i] / 0.4f;
            px4   q = c[i];
            c[i]    = (px4){fmaxf(0, q.r - (1 - a)), fmaxf(0, q.g - (1 - a)), fmaxf(0, q.b - (1 - a)), a};
        }
    }
    free(dark);
    free(ground);
    return c;
}

int main(int argc, char ** argv)
{
    if (argc != 7 && argc != 8)
    {
        fprintf(stderr, "usage: %s sheet.png first count zoom strip.png preview.png [frame height] < list\n",
                argv[0]);
        return 1;
    }
    SDL_Surface * raw = IMG_Load(argv[1]);
    if (!raw)
    {
        fprintf(stderr, "cannot read %s: %s\n", argv[1], IMG_GetError());
        return 1;
    }
    SDL_Surface * orig  = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_ARGB8888, 0);
    FW                  = orig->w;
    if (argc == 8)
        FH = atoi(argv[7]);
    int           first = atoi(argv[2]), count = atoi(argv[3]), Z = atoi(argv[4]);
    if (count <= 0 || Z <= 0 || first < 0 || (first + count) * FH > orig->h)
    {
        fprintf(stderr, "bad arguments\n");
        return 1;
    }
    int OW = FW * Z, OH = FH * Z;
    /* each frame: premultiplied, built up item by item */
    px4 * frames  = calloc((size_t)count * OW * OH, sizeof(px4));
    int * painted = calloc(count, sizeof(int)); /* which parts: 1 top, 2 bottom */

    /* the preview: one column per item */
    enum { MAXITEMS = 64 };
    struct
    {
        int frame, y0, y1;
    } shown[MAXITEMS];
    int  nshown = 0;
    char line[1024];
    while (fgets(line, sizeof line, stdin))
    {
        line[strcspn(line, "\r\n")] = 0;
        char * name  = strtok(line, "|");
        char * fs    = strtok(NULL, "|");
        char * part  = strtok(NULL, "|");
        char * file  = strtok(NULL, "|");
        if (!name || !fs || !part || !file)
            continue;
        int frame = atoi(fs);
        if (frame < first || frame >= first + count)
            continue;
        if (!strcmp(part, "none"))
        {
            painted[frame - first] = 3; /* drawn as nothing */
            continue;
        }
        int y0 = 0, y1 = FH; /* the item's rows in its frame */
        if (!strcmp(part, "top"))
            y1 = FH / 2;
        else if (!strcmp(part, "bottom"))
            y0 = FH / 2;
        SDL_Surface * pr = IMG_Load(file);
        if (!pr)
        {
            fprintf(stderr, "%s: cannot read %s: %s\n", name, file, IMG_GetError());
            return 1;
        }
        SDL_Surface * paint = SDL_ConvertSurfaceFormat(pr, SDL_PIXELFORMAT_ARGB8888, 0);
        SDL_FreeSurface(pr);
        int   pw = paint->w, ph = paint->h;
        px4 * cut = cut_out(paint);

        /* the painted item's box */
        int px0 = pw, py0 = ph, px1 = -1, py1 = -1;
        for (int y = 0; y < ph; y++)
            for (int x = 0; x < pw; x++)
                if (cut[y * pw + x].a > 0.5f)
                {
                    if (x < px0) px0 = x;
                    if (x > px1) px1 = x;
                    if (y < py0) py0 = y;
                    if (y > py1) py1 = y;
                }
        /* the original item's box in its part of the frame */
        int ox0 = FW, oy0 = FH, ox1 = -1, oy1 = -1;
        for (int y = y0; y < y1; y++)
            for (int x = 0; x < FW; x++)
                if (get32(orig, x, frame * FH + y) >> 24)
                {
                    if (x < ox0) ox0 = x;
                    if (x > ox1) ox1 = x;
                    if (y < oy0) oy0 = y;
                    if (y > oy1) oy1 = y;
                }
        if (px1 < 0 || ox1 < 0)
        {
            fprintf(stderr, "%s: nothing found\n", name);
            return 1;
        }
        float bw = (ox1 - ox0 + 1) * Z, bh = (oy1 - oy0 + 1) * Z;
        float s  = fminf(bw / (px1 - px0 + 1), bh / (py1 - py0 + 1));
        /* where painted pixel (px0, py1+1) lands: centred across, on the bottom */
        float ax = ox0 * Z + (bw - (px1 - px0 + 1) * s) / 2 - px0 * s;
        float ay = (oy1 + 1) * Z - (py1 + 1) * s;
        printf("%-12s frame %3d %-6s painted %dx%d, box %gx%g, scale %.3f\n", name, frame, part,
               px1 - px0 + 1, py1 - py0 + 1, bw, bh, s);

        /* the item scaled down: average the painted pixels each output pixel covers */
        int   ry0 = y0 * Z, ry1 = y1 * Z;
        px4 * item = calloc((size_t)OW * OH, sizeof(px4));
        for (int y = ry0; y < ry1; y++)
            for (int x = 0; x < OW; x++)
            {
                float sx0 = (x - ax) / s, sx1 = (x + 1 - ax) / s;
                float sy0 = (y - ay) / s, sy1 = (y + 1 - ay) / s;
                px4   acc = {0, 0, 0, 0};
                int   cnt = 0;
                for (int py = (int)floorf(sy0); py < (int)ceilf(sy1); py++)
                    for (int qx = (int)floorf(sx0); qx < (int)ceilf(sx1); qx++)
                    {
                        cnt++;
                        if (qx < 0 || py < 0 || qx >= pw || py >= ph)
                            continue;
                        px4 q = cut[py * pw + qx];
                        acc.r += q.r;
                        acc.g += q.g;
                        acc.b += q.b;
                        acc.a += q.a;
                    }
                if (cnt)
                    item[y * OW + x] =
                        (px4){acc.r / cnt, acc.g / cnt, acc.b / cnt, acc.a / cnt};
            }
        free(cut);
        SDL_FreeSurface(paint);

        /* a soft shadow: the item's shape moved down and left, blurred, within its part */
        int    dx = Z * 3 / 4, dy = Z * 3 / 4, R = Z / 2;
        float  shade = 0.45f;
        float * sh = calloc((size_t)OW * OH, sizeof(float));
        for (int y = ry0; y < ry1; y++)
            for (int x = 0; x < OW; x++)
            {
                float sum = 0;
                int   cnt = 0;
                for (int v = -R; v <= R; v++)
                    for (int u = -R; u <= R; u++)
                    {
                        int sx = x + dx + u, sy = y - dy + v;
                        cnt++;
                        if (sx >= 0 && sx < OW && sy >= ry0 && sy < ry1)
                            sum += item[sy * OW + sx].a;
                    }
                sh[y * OW + x] = sum / cnt * shade;
            }
        px4 * f = frames + (size_t)(frame - first) * OW * OH;
        for (int y = ry0; y < ry1; y++)
            for (int x = 0; x < OW; x++)
            {
                px4   q = item[y * OW + x];
                float sa = sh[y * OW + x] * (1 - q.a); /* shadow under the item */
                /* item over shadow, over what the frame already has (the other half) */
                px4 top = {q.r, q.g, q.b, q.a + sa};
                px4 old = f[y * OW + x];
                f[y * OW + x] = (px4){top.r + old.r * (1 - top.a), top.g + old.g * (1 - top.a),
                                      top.b + old.b * (1 - top.a), top.a + old.a * (1 - top.a)};
            }
        free(sh);
        free(item);
        painted[frame - first] |= (y0 == 0 && y1 == FH) ? 3 : (y0 == 0 ? 1 : 2);
        if (nshown < MAXITEMS)
        {
            shown[nshown].frame = frame;
            shown[nshown].y0    = y0;
            shown[nshown].y1    = y1;
            nshown++;
        }
    }

    SDL_Surface * strip = SDL_CreateRGBSurfaceWithFormat(0, OW, OH * count, 32, SDL_PIXELFORMAT_ARGB8888);
    SDL_FillRect(strip, NULL, 0);
    for (int k = 0; k < count; k++)
        for (int y = 0; y < OH; y++)
            for (int x = 0; x < OW; x++)
            {
                int  half = y < OH / 2 ? 1 : 2;
                uint32_t p = 0;
                if (painted[k] & half)
                {
                    px4 q = frames[((size_t)k * OH + y) * OW + x];
                    if (q.a > 0.002f)
                    {
                        uint32_t A = (uint32_t)fminf(255, q.a * 255 + 0.5f);
                        uint32_t r = (uint32_t)fminf(255, q.r / q.a * 255 + 0.5f);
                        uint32_t g = (uint32_t)fminf(255, q.g / q.a * 255 + 0.5f);
                        uint32_t b = (uint32_t)fminf(255, q.b / q.a * 255 + 0.5f);
                        p = A << 24 | r << 16 | g << 8 | b;
                    }
                }
                else
                {
                    /* not painted: the original, enlarged */
                    uint32_t o = get32(orig, x / Z, (first + k) * FH + y / Z);
                    if (o >> 24)
                        p = o | 0xff000000;
                }
                put32(strip, x, k * OH + y, p);
            }

    /* preview: per item, the original part enlarged above the painted part, on grey */
    int gap = 8, cols = nshown ? nshown : 1;
    SDL_Surface * prev = SDL_CreateRGBSurfaceWithFormat(0, cols * (OW + gap) + gap, 2 * OH + 3 * gap, 32,
                                                        SDL_PIXELFORMAT_ARGB8888);
    SDL_FillRect(prev, NULL, 0xff707070);
    for (int i = 0; i < nshown; i++)
    {
        int bx = gap + i * (OW + gap), k = shown[i].frame - first;
        for (int y = shown[i].y0 * Z; y < shown[i].y1 * Z; y++)
            for (int x = 0; x < OW; x++)
            {
                uint32_t o = get32(orig, x / Z, shown[i].frame * FH + y / Z);
                if (o >> 24)
                    put32(prev, bx + x, gap + y, o | 0xff000000);
                uint32_t q = get32(strip, x, k * OH + y);
                float    a = (q >> 24) / 255.0f;
                uint32_t c = 0xff000000;
                for (int sh = 0; sh <= 16; sh += 8)
                    c |= (uint32_t)(((q >> sh) & 255) * a + 0x70 * (1 - a)) << sh;
                put32(prev, bx + x, 2 * gap + OH + y, c);
            }
    }
    if (IMG_SavePNG(strip, argv[5]) || IMG_SavePNG(prev, argv[6]))
    {
        fprintf(stderr, "cannot write: %s\n", IMG_GetError());
        return 1;
    }
    printf("wrote %s (%d x %d) and %s\n", argv[5], OW, OH * count, argv[6]);
    return 0;
}
