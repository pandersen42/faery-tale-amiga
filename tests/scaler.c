// tests/scaler.c: xbr2x (xbr.c), the 2xBR smoothing filter the display runs every frame.
//
// A flat image stays flat; the output is exactly 2w x 2h, every pixel written and nothing past
// it; a one-pixel diagonal comes out with blended corners; and a fixed 16 x 16 picture gives the
// same output as when the test was written (a characterisation checksum: if a change to the
// filter is meant, check the new picture by eye and update it). Run with `make test`.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"
#include "t.h"
#include "xbr.h"

#include <stdlib.h>

#define BLACK 0xff000000u
#define WHITE 0xffffffffu
#define UNSET 0x12345678u /* a value the filter never writes, to find pixels it skipped */

static uint32_t fnv(const uint32_t * p, int n)
{
    uint32_t h = 2166136261u;
    for (int i = 0; i < n; i++)
        for (int b = 0; b < 4; b++)
        {
            h ^= (p[i] >> (8 * b)) & 0xff;
            h *= 16777619u;
        }
    return h;
}

/* scale w x h of src into a buffer with 64 spare pixels after it; returns the buffer */
static uint32_t * scale(const uint32_t * src, int w, int h)
{
    int        n   = 4 * w * h;
    uint32_t * dst = malloc(sizeof(uint32_t) * (n + 64));
    for (int i = 0; i < n + 64; i++)
        dst[i] = UNSET;
    xbr2x(src, w, h, dst);
    for (int i = n; i < n + 64; i++)
        EXPECT_EQ(dst[i], UNSET); /* nothing written past 2w x 2h */
    return dst;
}

int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;
    logfilep = fopen("/dev/null", "w");

    /* flat images, odd sizes and the smallest: every output pixel is the one colour */
    static const int sizes[][2] = {{1, 1}, {3, 2}, {7, 5}, {16, 16}, {320, 4}};
    for (size_t k = 0; k < sizeof sizes / sizeof sizes[0]; k++)
    {
        int        w = sizes[k][0], h = sizes[k][1];
        uint32_t * src = malloc(sizeof(uint32_t) * w * h);
        for (int i = 0; i < w * h; i++)
            src[i] = 0xff3060c0u;
        uint32_t * dst  = scale(src, w, h);
        int        flat = 1;
        for (int i = 0; i < 4 * w * h; i++)
            flat &= dst[i] == 0xff3060c0u;
        EXPECT(flat);
        free(src);
        free(dst);
    }

    /* a one-pixel white diagonal on black: the steps get blended sub-pixels, which are
       neither black nor white, and every output pixel is written */
    {
        uint32_t src[8 * 8];
        for (int y = 0; y < 8; y++)
            for (int x = 0; x < 8; x++)
                src[y * 8 + x] = x == y ? WHITE : BLACK;
        uint32_t * dst = scale(src, 8, 8);
        int        blended = 0, unset = 0;
        for (int i = 0; i < 16 * 16; i++)
        {
            blended += dst[i] != BLACK && dst[i] != WHITE && dst[i] != UNSET;
            unset += dst[i] == UNSET;
        }
        EXPECT(blended > 0);
        EXPECT_EQ(unset, 0);
        /* a pixel far from the line keeps its colour */
        EXPECT_EQ(dst[2 * 16 + 12], BLACK);
        free(dst);
    }

    /* the fixed picture: a diagonal, a lower-right block and a checkerboard of 4 x 4 squares */
    {
        uint32_t src[16 * 16];
        for (int y = 0; y < 16; y++)
            for (int x = 0; x < 16; x++)
            {
                uint32_t c = BLACK;
                if (x == y)
                    c = WHITE;
                else if (x + y > 20)
                    c = 0xff3060c0u;
                else if ((x / 4 + y / 4) & 1)
                    c = 0xffc04020u;
                src[y * 16 + x] = c;
            }
        uint32_t * dst = scale(src, 16, 16);
        EXPECT_EQ(fnv(dst, 32 * 32), 0x5e876885u);
        free(dst);
    }

    return t_done("scaler", "flat, size, blended diagonal, pinned picture");
}
