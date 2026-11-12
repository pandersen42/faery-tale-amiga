// tests/movement.c: newx, newy and wrap (fsubs.c) against a model of the 1987 assembler.
//
// The model works on 32-bit registers the way the 68000 does (cmp.b, add.b, muls.w, lsr.w,
// add.w, and.l, or.w), so the test checks the C translation, not itself. Run with `make test`.

#include <stdint.h>
#include <stdio.h>

int16_t newx(int16_t x, int16_t dir, int16_t speed);
int16_t newy(int16_t y, int16_t dir, int16_t speed);
int16_t wrap(int16_t v);
extern FILE * logfilep;   // the game's run log, which newx and newy write to

static const int16_t xdir[] = {-2, 0, 2, 3, 2, 0, -2, -3, 0, 0};
static const int16_t ydir[] = {-2, -3, -2, 0, 2, 3, 2, 0, 0, 0};

// set the low word of a register, keeping the high word, as a .w instruction does
static uint32_t set_w(uint32_t reg, uint16_t w) { return (reg & 0xffff0000u) | w; }

// _newx and _newy: the arguments are longs; the result is d0, of which the caller keeps a word.
// Only directions whose high bits are clear are modelled: with (dir & 0xff) <= 7 and high bits
// set, the assembler reads past the end of its table.
static int16_t model(const int16_t * table, int keep_top_bit, int32_t coord, int32_t dir, int32_t speed)
{
    uint32_t d0 = (uint32_t)coord;
    uint32_t d2 = (uint32_t)dir;
    uint32_t d3 = (uint32_t)speed;
    uint32_t d1 = d0;                          // move.l d0,d1 (newy only)
    if ((uint8_t)d2 > 7)                       // cmp.b #7,d2; bhi.s: unsigned, low byte
        return (int16_t)d0;
    d2 = (d2 & 0xffffff00u) | (uint8_t)(d2 + d2);         // add.b d2,d2
    d2 = set_w(d2, (uint16_t)table[(uint16_t)d2 / 2]);    // move.w (a0,d2),d2
    d3 = (uint32_t)((int32_t)(int16_t)d2 * (int16_t)d3);  // muls.w d2,d3
    d3 = set_w(d3, (uint16_t)d3 >> 1);                    // lsr.w #1,d3
    d0 = set_w(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d3)); // add.w d3,d0
    d0 &= 0x7fff;                                         // and.l #$07fff,d0
    if (keep_top_bit)
    {
        d1 = set_w(d1, (uint16_t)d1 & 0x8000);            // and.w #$8000,d1
        d0 = set_w(d0, (uint16_t)d0 | (uint16_t)d1);      // or.w d1,d0
    }
    return (int16_t)d0;
}

int main(void)
{
    // 0-9 are the directions the game uses (8 and 9 are "still"); the rest have a low byte
    // above 7, which the assembler's unsigned compare turns away, so the coordinate comes back
    // unchanged. -1 and -2 are what a direction computed as d - 1 or d - 2 without "& 7" gives.
    static const int16_t dirs[]   = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 127, 128, 255, -1, -2, -8, -128};
    static const int16_t coords[] = {0, 1, 2, 100, 0x3fff, 0x4000, 0x7ffe, 0x7fff,
                                     (int16_t)0x8000, (int16_t)0x8001, (int16_t)0xbfff, (int16_t)0xffff};
    int checks = 0, failures = 0;

    logfilep = fopen("/dev/null", "w");

    for (size_t di = 0; di < sizeof dirs / sizeof dirs[0]; di++)
        for (int16_t speed = 0; speed <= 8; speed++)
            for (size_t ci = 0; ci < sizeof coords / sizeof coords[0]; ci++)
            {
                int16_t dir = dirs[di], c = coords[ci];
                int16_t want_x = model(xdir, 0, c, dir, speed);
                int16_t want_y = model(ydir, 1, c, dir, speed);
                int16_t got_x  = newx(c, dir, speed);
                int16_t got_y  = newy(c, dir, speed);
                checks += 2;
                if (got_x != want_x)
                {
                    if (failures++ < 20)
                        printf("FAIL newx(%d, %d, %d) = %d, the assembler gives %d\n", c, dir, speed, got_x, want_x);
                }
                if (got_y != want_y)
                {
                    if (failures++ < 20)
                        printf("FAIL newy(%d, %d, %d) = %d, the assembler gives %d\n", c, dir, speed, got_y, want_y);
                }
            }

    // _wrap: btst #14,d0; beq.s wrap1; or.w #$8000,d0; rts; wrap1: and.w #$7fff,d0; rts.
    // The caller keeps the low word, so every 16-bit value is checked.
    for (int32_t v = -32768; v <= 32767; v++)
    {
        uint32_t d0 = (uint32_t)v;
        if (d0 & (1u << 14))
            d0 = set_w(d0, (uint16_t)d0 | 0x8000);
        else
            d0 = set_w(d0, (uint16_t)d0 & 0x7fff);
        int16_t want = (int16_t)d0;
        int16_t got  = wrap((int16_t)v);
        checks++;
        if (got != want && failures++ < 20)
            printf("FAIL wrap(%d) = %d, the assembler gives %d\n", v, got, want);
    }

    if (failures)
    {
        printf("movement: %d of %d checks failed\n", failures, checks);
        return 1;
    }
    printf("movement: all %d checks passed\n", checks);
    return 0;
}
