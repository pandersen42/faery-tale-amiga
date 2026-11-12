// tests/endian.c: the byte-order helpers in sdlsubs.c.
//
// swap_endian and swap_endian16 reverse the bytes on a little-endian host and leave them alone
// on a big-endian one (big_endian, set by sdl_init, is set both ways here); read_be32 reads the
// Amiga's order from any address, aligned or not. Run with `make test`.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"
#include "t.h"

int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;
    logfilep = fopen("/dev/null", "w");

    big_endian = FALSE;
    EXPECT_EQ(swap_endian(0x11223344u), 0x44332211u);
    EXPECT_EQ(swap_endian(0x80000001u), 0x01000080u);
    EXPECT_EQ(swap_endian(0), 0);
    EXPECT_EQ(swap_endian(0xffffffffu), 0xffffffffu);
    EXPECT_EQ(swap_endian(swap_endian(0xdeadbeefu)), 0xdeadbeefu);
    EXPECT_EQ(swap_endian16(0x1122), 0x2211);
    EXPECT_EQ(swap_endian16(0x8001), 0x0180);
    EXPECT_EQ(swap_endian16(0xff00), 0x00ff);
    EXPECT_EQ(swap_endian16(swap_endian16(0xbeef)), 0xbeef);

    big_endian = TRUE;
    EXPECT_EQ(swap_endian(0x11223344u), 0x11223344u);
    EXPECT_EQ(swap_endian16(0x1122), 0x1122);

    /* read_be32 doesn't depend on big_endian, and reads at every alignment */
    static const uint8_t bytes[] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};
    for (int flag = 0; flag < 2; flag++)
    {
        big_endian = flag;
        EXPECT_EQ(read_be32(bytes + 0), 0x00112233u);
        EXPECT_EQ(read_be32(bytes + 1), 0x11223344u);
        EXPECT_EQ(read_be32(bytes + 2), 0x22334455u);
        EXPECT_EQ(read_be32(bytes + 3), 0x33445566u);
        EXPECT_EQ(read_be32(bytes + 5), 0x55667788u);
    }

    return t_done("endian", "swaps both ways, big-endian reads at every alignment");
}
