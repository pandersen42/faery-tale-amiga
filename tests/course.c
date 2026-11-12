// tests/course.c: set_course (fmain2.c) against a model of the 1987 assembler.
//
// The model works on 32-bit registers the way the 68000 does (neg.w, add.w, tst.w, lsr.w,
// cmp.w with bge, cmp.b, sub.b, move.b), following the listing in fmain2.c's comments line by
// line, so the test checks the C translation, not itself. The one random draw (_rand) is
// followed with a copy of the game's generator (rand_r from the same seed, as ft_rand does), so
// the test also checks that a draw is made exactly when the assembler makes one.
// Run with `make test`.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"
#include "t.h"

#include <stdlib.h>

void set_course(int32_t object, int32_t target_x, int32_t target_y, int32_t mode);

static const uint8_t com2[10] = {0, 1, 2, 7, 9, 3, 6, 5, 4, 0};
static unsigned int  shadow_seed = 1; /* ft_rand's state, followed */

static uint32_t set_w(uint32_t reg, uint16_t w) { return (reg & 0xffff0000u) | w; }
static uint32_t set_b(uint32_t reg, uint8_t b) { return (reg & 0xffffff00u) | b; }

struct result
{
    char state, facing;
    int  drew;
};

// _set_course, register by register; state and facing start as given
static struct result model(uint16_t abs_x, uint16_t abs_y, int32_t tx, int32_t ty, int32_t mode,
                           char state, char facing)
{
    struct result r = {state, facing, 0};
    uint32_t      d0 = (uint32_t)tx, d1 = (uint32_t)ty, d3 = (uint32_t)mode, d4, d5, d6, d7;
    if ((uint8_t)d3 != 6) // cmp.b #6,d3; beq.s 1$
    {
        d0 = set_w(d0, (uint16_t)-(uint16_t)d0);            // neg.w d0
        d1 = set_w(d1, (uint16_t)-(uint16_t)d1);            // neg.w d1
        d0 = set_w(d0, (uint16_t)((uint16_t)d0 + abs_x));   // add.w abs_x(a1),d0
        d1 = set_w(d1, (uint16_t)((uint16_t)d1 + abs_y));   // add.w abs_y(a1),d1
    }
    d6 = 0;                                                 // clr.l d6
    d7 = 0;                                                 // clr.l d7
    if ((int16_t)d0 != 0)                                   // tst.w d0; beq 3$
    {
        if ((int16_t)d0 < 0)                                // bmi 2$
        {
            d0 = set_w(d0, (uint16_t)-(uint16_t)d0);        // neg.w d0
            d6 = (uint32_t)-1;                              // moveq #-1,d6
        }
        else
            d6 = 1;                                         // moveq #1,d6
    }
    if ((int16_t)d1 != 0)
    {
        if ((int16_t)d1 < 0)
        {
            d1 = set_w(d1, (uint16_t)-(uint16_t)d1);
            d7 = (uint32_t)-1;
        }
        else
            d7 = 1;
    }
    if ((uint8_t)d3 != 4)                                   // cmp.b #4,d3; beq 6$
    {
        d4 = set_w(0, (uint16_t)d0);                        // move.w d0,d4
        d4 = set_w(d4, (uint16_t)d4 >> 1);                  // lsr.w #1,d4
        if (!((int16_t)d1 >= (int16_t)d4))                  // cmp.w d4,d1; bge.s 55$
            d7 = 0;                                         // clr.l d7
        d4 = set_w(d4, (uint16_t)d1);                       // move.w d1,d4
        d4 = set_w(d4, (uint16_t)d4 >> 1);                  // lsr.w #1,d4
        if (!((int16_t)d0 >= (int16_t)d4))                  // cmp.w d4,d0; bge.s 6$
            d6 = 0;                                         // clr.l d6
    }
    d4 = 0;                                                 // clr.l d4
    d5 = set_w(0, (uint16_t)d0);                            // move.w d0,d5
    d5 = set_w(d5, (uint16_t)((uint16_t)d5 + (uint16_t)d1)); // add.w d1,d5
    if ((uint8_t)d3 == 1 && (int16_t)d5 < 40)               // cmp.w #40,d5; bge.s 7$
        d4 = 1;
    if ((uint8_t)d3 == 2 && (int16_t)d5 < 30)               // cmp.w #30,d5; bge.s 8$
        d4 = 1;
    if ((uint8_t)d3 == 3)
    {
        d6 = set_b(d6, (uint8_t)-(uint8_t)d6);              // neg.b d6
        d7 = set_b(d7, (uint8_t)-(uint8_t)d7);              // neg.b d7
    }
    d5 = 4;                                                 // moveq #4,d5
    d5 = set_b(d5, (uint8_t)((uint8_t)d5 - (uint8_t)d7));   // sub.b d7,d5 (three times)
    d5 = set_b(d5, (uint8_t)((uint8_t)d5 - (uint8_t)d7));
    d5 = set_b(d5, (uint8_t)((uint8_t)d5 - (uint8_t)d7));
    d5 = set_b(d5, (uint8_t)((uint8_t)d5 - (uint8_t)d6));   // sub.b d6,d5
    d5 = set_b(d5, com2[(uint16_t)d5]);                     // move.b (a0,d5.w),d5
    if ((uint8_t)d5 == 9)                                   // cmp.b #9,d5; bne.s 9$
    {
        r.state = STILL;                                    // move.b #13,state(a1)
        return r;
    }
    uint32_t rnd = (uint32_t)(rand_r(&shadow_seed) & 0x7fffffff); // jsr _rand
    r.drew       = 1;
    if (rnd & 2)                                            // btst #1,d0; beq 10$
        d5 = set_b(d5, (uint8_t)((uint8_t)d5 + (uint8_t)d4)); // add.b d4,d5
    else
        d5 = set_b(d5, (uint8_t)((uint8_t)d5 - (uint8_t)d4)); // sub.b d4,d5
    d5      = set_b(d5, (uint8_t)d5 & 7);                   // and.b #7,d5
    r.facing = (char)(uint8_t)d5;                           // move.b d5,facing(a1)
    if ((uint8_t)d3 != 5)                                   // cmp.b #5,d3; beq 99$
        r.state = WALKING;                                  // move.b #12,state(a1)
    return r;
}

static void check(uint16_t ax, uint16_t ay, int32_t tx, int32_t ty, int32_t mode)
{
    struct shape * an = &anim_list[3];
    an->abs_x         = ax;
    an->abs_y         = ay;
    an->state         = 0;
    an->facing        = 3;
    struct result want = model(ax, ay, tx, ty, mode, 0, 3);
    set_course(3, tx, ty, mode);
    t_checks++;
    if (an->state != want.state || an->facing != want.facing)
        T_FAIL("set_course from %u,%u to %d,%d mode %d: state %d facing %d, the assembler gives "
               "state %d facing %d",
               ax, ay, tx, ty, mode, an->state, an->facing, want.state, want.facing);
}

int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;
    logfilep = fopen("/dev/null", "w");

    // the start of the generator's sequence, so the draws stay in step (tests/random.c pins it)
    static const int32_t offsets[] = {0,   1,   2,   3,    7,    8,    15,    16,     19,     20,
                                      29,  30,  39,  40,   41,   63,   64,    100,    255,    256,
                                      1000, 4095, 16383, 16384, 32767, -1, -2, -20, -39, -40,
                                      -100, -1000, -16384, -32767, -32768};
    static const uint16_t starts[] = {0, 100, 0x4000, 0x7fff, 0x8000, 0xfff0};
    int32_t               n        = sizeof offsets / sizeof offsets[0];
    for (int32_t mode = 0; mode <= 7; mode++)
        for (size_t s = 0; s < sizeof starts / sizeof starts[0]; s++)
            for (int32_t i = 0; i < n; i++)
                for (int32_t k = 0; k < n; k++)
                {
                    uint16_t ax = starts[s], ay = (uint16_t)(starts[s] + 37);
                    if (mode == 6) // the target is the difference itself
                        check(ax, ay, offsets[i], offsets[k], mode);
                    else
                        check(ax, ay, (int32_t)(uint16_t)(ax - offsets[i]),
                              (int32_t)(uint16_t)(ay - offsets[k]), mode);
                }

    // the generator is still in step: the next draws are the model's next ones
    for (int i = 0; i < 3; i++)
        EXPECT_EQ(ft_rand(), rand_r(&shadow_seed) & 0x7fffffff);

    // a few by hand, in the game's compass (0 north-west, 1 north, 2 north-east, 3 east, 4
    // south-east, 5 south, 6 south-west, 7 west): due east of the target, mode 0, it faces
    // west and walks
    anim_list[3].abs_x = 1000, anim_list[3].abs_y = 1000, anim_list[3].state = 0;
    set_course(3, 900, 1000, 0);
    (void)rand_r(&shadow_seed);
    EXPECT_EQ(anim_list[3].facing, 7);
    EXPECT_EQ(anim_list[3].state, WALKING);
    // on the target: stands still, facing kept, no draw
    anim_list[3].facing = 2;
    set_course(3, 1000, 1000, 0);
    EXPECT_EQ(anim_list[3].state, STILL);
    EXPECT_EQ(anim_list[3].facing, 2);
    // mode 3, away: the target to the south-west, so it faces north-east
    anim_list[3].state = 0;
    set_course(3, 900, 1100, 3);
    (void)rand_r(&shadow_seed);
    EXPECT_EQ(anim_list[3].facing, 2);
    EXPECT_EQ(anim_list[3].state, WALKING);
    // mode 5: faces the target, due east, but isn't set walking
    anim_list[3].state = 0;
    set_course(3, 1100, 1000, 5);
    (void)rand_r(&shadow_seed);
    EXPECT_EQ(anim_list[3].facing, 3);
    EXPECT_EQ(anim_list[3].state, 0);

    return t_done("course", "every mode against the assembler's model, from 6 starts to 1225 "
                            "targets each; the draws in step; four by hand");
}
