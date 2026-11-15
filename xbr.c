// xbr.c - pixel-art smoothing filter for the SDL display
//
// An implementation of Hyllian's 2xBR (level 2) scaler: each source pixel
// becomes a 2x2 block, and where the pixel sits on the corner of an edge the
// corner sub-pixels are blended towards the neighbouring colour, so diagonal
// edges come out smooth instead of stair-stepped.  Running it twice gives 4x.
//
// Works on 0xAARRGGBB pixels.  MIT licensed, as the rest of this port.

#include "xbr.h"

#include "par.h"

#include <stdlib.h>
#include <string.h>

/* YUV of each pixel, for the perceptual colour distance */
static int * yuv_buf;
static int   yuv_cap;

static inline int iabs(int v)
{
    return v < 0 ? -v : v;
}

/* false if there's no memory for the buffer: then nothing is kept, and the next call tries
   again */
static int make_yuv(const uint32_t * src, int n)
{
    if (n * 3 > yuv_cap)
    {
        free(yuv_buf);
        yuv_buf = malloc(sizeof(int) * n * 3);
        yuv_cap = yuv_buf ? n * 3 : 0;
        if (!yuv_buf)
            return 0;
    }
    for (int i = 0; i < n; i++)
    {
        int r = (src[i] >> 16) & 0xff, g = (src[i] >> 8) & 0xff, b = src[i] & 0xff;
        yuv_buf[i * 3 + 0] = (299 * r + 587 * g + 114 * b) / 1000;
        yuv_buf[i * 3 + 1] = (-169 * r - 331 * g + 500 * b) / 1000;
        yuv_buf[i * 3 + 2] = (500 * r - 419 * g - 81 * b) / 1000;
    }
    return 1;
}

/* weighted YUV distance between pixels a and b (indices) */
static inline int dist(int a, int b)
{
    const int * p = yuv_buf + a * 3;
    const int * q = yuv_buf + b * 3;
    return 48 * iabs(p[0] - q[0]) + 7 * iabs(p[1] - q[1]) + 6 * iabs(p[2] - q[2]);
}

/* mix colour b into a: a + (b - a) * num / 4 */
static inline uint32_t mix(uint32_t a, uint32_t b, int num)
{
    uint32_t out = 0xff000000;
    for (int sh = 0; sh <= 16; sh += 8)
    {
        int ca = (a >> sh) & 0xff, cb = (b >> sh) & 0xff;
        out |= (uint32_t)(ca + (cb - ca) * num / 4) << sh;
    }
    return out;
}

/* rotate an offset a quarter turn, r times */
static inline void rot(int * dx, int * dy, int r)
{
    for (int i = 0; i < r; i++)
    {
        int t = *dx;
        *dx   = -*dy;
        *dy   = t;
    }
}

/* neighbour offsets used by one corner, for each quarter-turn rotation */
enum { NB, NC, ND, NF, NG, NH, NI, NF4, NI4, NH5, NI5, NUM_N };
static const int base_off[NUM_N][2] = {
    {0, -1}, {1, -1}, {-1, 0}, {1, 0}, {-1, 1}, {0, 1}, {1, 1}, {2, 0}, {2, 1}, {0, 2}, {1, 2}};

struct xbr_job
{
    const uint32_t * src;
    uint32_t *       dst;
    int              w, h;
    int              off[4][NUM_N][2];
    int              sub[4][3][2];
};

static void xbr_rows(void * p, int y0, int y1);

void xbr2x(const uint32_t * src, int w, int h, uint32_t * dst)
{
    struct xbr_job job   = {src, dst, w, h, {{{0}}}, {{{0}}}};
    int (*off)[NUM_N][2] = job.off;
    int (*sub)[3][2] = job.sub; /* corner, along, up sub-pixel (row, column) for each rotation */

    for (int r = 0; r < 4; r++)
    {
        for (int k = 0; k < NUM_N; k++)
        {
            int dx = base_off[k][0], dy = base_off[k][1];
            rot(&dx, &dy, r);
            off[r][k][0] = dx;
            off[r][k][1] = dy;
        }
        static const int sp[3][2] = {{1, 1}, {-1, 1}, {1, -1}};
        for (int k = 0; k < 3; k++)
        {
            int dx = sp[k][0], dy = sp[k][1];
            rot(&dx, &dy, r);
            sub[r][k][0] = (dy + 1) / 2;
            sub[r][k][1] = (dx + 1) / 2;
        }
    }

    if (!make_yuv(src, w * h))
    {
        /* out of memory: plain doubling this frame, rather than writing through a null buffer */
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
            {
                uint32_t c                          = src[y * w + x];
                dst[(2 * y) * 2 * w + 2 * x]         = c;
                dst[(2 * y) * 2 * w + 2 * x + 1]     = c;
                dst[(2 * y + 1) * 2 * w + 2 * x]     = c;
                dst[(2 * y + 1) * 2 * w + 2 * x + 1] = c;
            }
        return;
    }
    /* each output row from the source alone (and make_yuv's table): bands on every core */
    par_rows(h, xbr_rows, &job);
}

static void xbr_rows(void * p, int y0, int y1)
{
    const struct xbr_job * j   = p;
    const uint32_t *       src = j->src;
    uint32_t *             dst = j->dst;
    int                    w = j->w, h = j->h;
    const int (*off)[NUM_N][2] = j->off;
    const int (*sub)[3][2]     = j->sub;
    for (int y = y0; y < y1; y++)
    {
        int inner_y = y >= 2 && y < h - 2;
        for (int x = 0; x < w; x++)
        {
            int      e  = y * w + x;
            uint32_t ec = src[e];
            uint32_t out[2][2] = {{ec, ec}, {ec, ec}};

            /* flat areas: nothing to smooth */
            int up = y > 0 ? e - w : e, dn = y < h - 1 ? e + w : e;
            int lf = x > 0 ? e - 1 : e, rt = x < w - 1 ? e + 1 : e;
            if (!(src[up] == ec && src[dn] == ec && src[lf] == ec && src[rt] == ec))
            {
                int inner = inner_y && x >= 2 && x < w - 2;
                for (int r = 0; r < 4; r++)
                {
                    int n[NUM_N];
                    for (int k = 0; k < NUM_N; k++)
                    {
                        int nx = x + off[r][k][0], ny = y + off[r][k][1];
                        if (!inner)
                        {
                            nx = nx < 0 ? 0 : nx >= w ? w - 1 : nx;
                            ny = ny < 0 ? 0 : ny >= h ? h - 1 : ny;
                        }
                        n[k] = ny * w + nx;
                    }
                    if (ec == src[n[NF]] || ec == src[n[NH]])
                        continue;

                    int de = dist(e, n[NC]) + dist(e, n[NG]) + dist(n[NI], n[NH5]) +
                             dist(n[NI], n[NF4]) + 4 * dist(n[NH], n[NF]);
                    int di = dist(n[NH], n[ND]) + dist(n[NH], n[NI5]) + dist(n[NF], n[NI4]) +
                             dist(n[NF], n[NB]) + 4 * dist(e, n[NI]);
                    if (de >= di)
                        continue;

                    uint32_t   px     = dist(e, n[NF]) <= dist(e, n[NH]) ? src[n[NF]] : src[n[NH]];
                    int        ke     = dist(n[NF], n[NG]), ki = dist(n[NH], n[NC]);
                    uint32_t * corner = &out[sub[r][0][0]][sub[r][0][1]];
                    uint32_t * along  = &out[sub[r][1][0]][sub[r][1][1]];
                    uint32_t * upper  = &out[sub[r][2][0]][sub[r][2][1]];

                    if (2 * ke <= ki && ec != src[n[NG]] && src[n[ND]] != src[n[NG]])
                    {
                        /* shallow edge */
                        *along  = mix(*along, px, 1);
                        *corner = mix(*corner, px, 3);
                    }
                    else if (2 * ki <= ke && ec != src[n[NC]] && src[n[NB]] != src[n[NC]])
                    {
                        /* steep edge */
                        *upper  = mix(*upper, px, 1);
                        *corner = mix(*corner, px, 3);
                    }
                    else
                        *corner = mix(*corner, px, 2);
                }
            }

            uint32_t * d = dst + (y * 2) * (w * 2) + x * 2;
            d[0]         = out[0][0];
            d[1]         = out[0][1];
            d[w * 2]     = out[1][0];
            d[w * 2 + 1] = out[1][1];
        }
    }
}
