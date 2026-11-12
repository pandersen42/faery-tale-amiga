// tests/keys.c: the key buffer and menu clicks in sdlsubs.c.
//
// add_to_keybuf and get_from_keybuf are a ring of KEYBUFFER_SIZE (128): first in, first out,
// across the wrap; a full buffer (127 keys) drops new keys and keeps the ones it has. A click
// in each of the menu's 12 slots (ft_mouse_pos, ft_mouse_button) queues 'a' + slot, and the
// release queues the same with the up bit (0x80); a click off the menu queues nothing. Run with
// `make test`.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"
#include "t.h"

static void drain(void)
{
    while (get_from_keybuf())
        ;
}

/* a click and release at the game's pixel (x, y): the mouse arrives in window pixels, the
   game's times 2 times the window scale */
static void click(int x, int y)
{
    ft_mouse_pos(x * 2 * sdl_window_scale, y * 2 * sdl_window_scale);
    ft_mouse_button(IEQUALIFIER_LEFTBUTTON);
    ft_mouse_button(0);
}

int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;
    logfilep = fopen("/dev/null", "w");

    /* empty: get gives 0 */
    EXPECT_EQ(get_from_keybuf(), 0);

    /* first in, first out, over the wrap at 128 several times */
    int order_ok = 1;
    for (int i = 0; i < 1000; i++)
    {
        add_to_keybuf(1 + i % 200);
        add_to_keybuf(1 + (i + 50) % 200);
        order_ok &= get_from_keybuf() == 1 + i % 200;
        order_ok &= get_from_keybuf() == 1 + (i + 50) % 200;
    }
    EXPECT(order_ok);
    EXPECT_EQ(get_from_keybuf(), 0);

    /* full: 200 keys in, the first 127 come out, the rest were dropped */
    for (int i = 0; i < 200; i++)
        add_to_keybuf(1 + i);
    int got = 0, kept_ok = 1, k;
    while ((k = get_from_keybuf()) != 0)
        kept_ok &= k == 1 + got++;
    EXPECT_EQ(got, KEYBUFFER_SIZE - 1);
    EXPECT(kept_ok);
    /* and the buffer works again afterwards */
    add_to_keybuf('x');
    EXPECT_EQ(get_from_keybuf(), 'x');
    EXPECT_EQ(get_from_keybuf(), 0);

    /* the menu: two columns, six rows of FTMOUSE_MENU_HEIGHT */
    for (float scale = 1; scale <= 2; scale++)
    {
        sdl_window_scale = scale;
        for (int slot = 0; slot < 12; slot++)
        {
            int x = slot % 2 ? FTMOUSE_MENU_MID_X + 10 : FTMOUSE_MENU_MIN_X + 5;
            int y = FTMOUSE_MIN_Y + 1 + (slot / 2) * FTMOUSE_MENU_HEIGHT;
            click(x, y);
            EXPECT_EQ(get_from_keybuf(), 'a' + slot);
            EXPECT_EQ(get_from_keybuf(), ('a' + slot) | IECODE_UP_PREFIX);
            EXPECT_EQ(get_from_keybuf(), 0);
        }
    }

    /* off the menu, left of it and right of it: nothing queued, press or release */
    click(FTMOUSE_MENU_MIN_X - 1, FTMOUSE_MIN_Y + 1);
    click(FTMOUSE_MENU_MAX_X + 1, FTMOUSE_MIN_Y + 1);
    click(100, 170);
    EXPECT_EQ(get_from_keybuf(), 0);

    /* the mouse is held to the screen: far below it is the bottom row, far right is off the
       menu */
    click(FTMOUSE_MENU_MIN_X + 5, 5000);
    EXPECT_EQ(get_from_keybuf(), 'k');
    EXPECT_EQ(get_from_keybuf(), 'k' | IECODE_UP_PREFIX);
    click(5000, 170);
    EXPECT_EQ(get_from_keybuf(), 0);

    /* a press with no release yet queues only the press */
    ft_mouse_pos((FTMOUSE_MENU_MIN_X + 5) * 4, (FTMOUSE_MIN_Y + 1) * 4);
    ft_mouse_button(IEQUALIFIER_LEFTBUTTON);
    ft_mouse_button(IEQUALIFIER_LEFTBUTTON); /* no change: nothing more */
    EXPECT_EQ(get_from_keybuf(), 'a');
    EXPECT_EQ(get_from_keybuf(), 0);
    ft_mouse_button(0);
    EXPECT_EQ(get_from_keybuf(), 'a' | IECODE_UP_PREFIX);
    drain();

    return t_done("keys", "ring order and wrap, full buffer, 12 menu slots at two scales");
}
