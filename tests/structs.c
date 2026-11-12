// tests/structs.c: the sizes and layouts the save file depends on.
//
// savegame (fmain2.c) writes anim_list, extent_list and the object lists as raw bytes, so a
// change to struct shape, extent or object (a field added, a type widened, padding moved) would
// silently change the save format. These sizes are the 1987 ones; the compile fails if one
// changes, and the run checks the field offsets the same way. struct missile lives in fmain.c,
// and isn't saved, so it isn't here. Run with `make test`.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"
#include "t.h"

#include <stddef.h>

_Static_assert(sizeof(struct shape) == 22, "struct shape is saved as 22 bytes");
_Static_assert(sizeof(struct object) == 6, "struct object is saved as 6 bytes");
_Static_assert(sizeof(struct extent) == 12, "struct extent is saved as 12 bytes");

int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;

    EXPECT_EQ(offsetof(struct shape, abs_x), 0);
    EXPECT_EQ(offsetof(struct shape, rel_y), 6);
    EXPECT_EQ(offsetof(struct shape, type), 8);
    EXPECT_EQ(offsetof(struct shape, facing), 17);
    EXPECT_EQ(offsetof(struct shape, vitality), 18);
    EXPECT_EQ(offsetof(struct shape, vel_x), 20);
    EXPECT_EQ(offsetof(struct shape, vel_y), 21);

    EXPECT_EQ(offsetof(struct object, xc), 0);
    EXPECT_EQ(offsetof(struct object, yc), 2);
    EXPECT_EQ(offsetof(struct object, ob_id), 4);
    EXPECT_EQ(offsetof(struct object, ob_stat), 5);

    EXPECT_EQ(offsetof(struct extent, x1), 0);
    EXPECT_EQ(offsetof(struct extent, y2), 6);
    EXPECT_EQ(offsetof(struct extent, etype), 8);
    EXPECT_EQ(offsetof(struct extent, v3), 11);

    /* the original stores negative numbers in plain char (an actor's environ, goal, state):
       the makefile's -fsigned-char must be in force */
    EXPECT((char)-1 < 0);

    return t_done("structs", "saved struct sizes and offsets, signed char");
}
