// tests/random.c: the game's random numbers (fsubs.c), pinned as they are now.
//
// A characterisation test, not a statement that they're right: ft_rand is the C library's
// rand() (never seeded, so every run starts the same), not the 1987 generator, and whether to
// change that is Paul's call. These are the first 20 values of ft_rand, then of bitrand(0xff),
// then of rnd(100), in one fresh process. If the generator is changed on purpose, update them.
// Other code calling the C library's rand() mustn't move them (macOS's libdispatch does, from its
// own threads), so the test calls it between the game's draws.
// Run with `make test`.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"
#include "t.h"

int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;
    logfilep = fopen("/dev/null", "w"); /* rnd logs each value */

    static const int32_t want_rand[20] = {
        16807,      282475249, 1622650073, 984943658,  1144108930, 470211272,  101027544,
        1457850878, 1458777923, 2007237709, 823564440,  1115438165, 1784484492, 74243042,
        114807987,  1137522503, 1441282327, 16531729,   823378840,  143542612};
    static const int32_t want_bitrand[20] = {47, 17,  45,  5,  88, 245, 107, 214, 136, 7,
                                             153, 146, 72, 51, 98, 65,  243, 13,  35,  229};
    static const int32_t want_rnd[20] = {67, 72, 93, 36, 85, 45, 28, 91, 94, 57,
                                         1,  53, 8,  44, 68, 90, 24, 96, 30, 3};

    for (int i = 0; i < 20; i++)
    {
        (void)rand(); /* someone else's draw */
        EXPECT_EQ(ft_rand(), want_rand[i]);
    }
    for (int i = 0; i < 20; i++)
    {
        (void)rand();
        EXPECT_EQ(bitrand(0xff), want_bitrand[i]);
    }
    for (int i = 0; i < 20; i++)
    {
        (void)rand();
        EXPECT_EQ(rnd(100), want_rnd[i]);
    }

    /* and the ranges hold over many more */
    int in_range = 1;
    for (int i = 0; i < 10000; i++)
    {
        int32_t r = ft_rand(), b = bitrand(0x1f), n = rnd(7);
        in_range &= r >= 0 && b >= 0 && b <= 0x1f && n >= 0 && n < 7;
    }
    EXPECT(in_range);

    return t_done("random", "the first 20 of ft_rand, bitrand and rnd, and their ranges, with "
                            "other callers of rand() between");
}
