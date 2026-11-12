// pad.c - game-pad input: a pad's sticks, triggers and buttons as the keys the game knows
//
// The game reads only key codes from its key buffer (add_to_keybuf), so a pad is turned into
// the same codes the keyboard gives and the game needs no change (APPLE-TV.md, section 4).
// Buttons are named by position, as SDL names them (Xbox: A south, B east, X west, Y north;
// PlayStation: Cross, Circle, Square, Triangle).
//
//   left stick      walk: eight directions, 45 degrees each, the keypad's codes 20-27; back in
//                   the dead zone, stop (the direction's key let go). Settled once per
//                   sdl_pump (pad_update), as a move's two axes come as two events
//   A, R2           fight, held (key '0'), as long as either is held
//   B               Look ('?')
//   X               Take ('T')
//   Y               Say ('S')
//   L3 / R3         Ask ('A') / Yell ('Y'), pressing the left or right stick
//   L1 / R1         the previous / next weapon the hero carries (keys '1' to '5': Dirk, Mace,
//                   Sword, Bow, Wand)
//   Menu (Start)    Space: pause and resume; skips the opening
//   View (Back)     the inventory ('I')
//
// Each button's key goes down when it is pressed and up when it is let go, as a keyboard's
// would. The d-pad, L2 and the right stick are left for the panel highlight, the magic wheel
// and the pause list (APPLE-TV.md, section 5), which need drawing of their own.

#include "ftale.h"
#include "pad.h"

#include <SDL.h>
#include <math.h>

extern UBYTE * stuff; /* fmain.c: what the hero carries; 0 to 4 are the five weapons */

static int stick_x, stick_y; /* the left stick */
static int walk_code;        /* the direction key held down, or 0 */
static int fight_by;         /* who holds fight: 1 = A, 2 = R2 */
static int r2_down;          /* R2 past its threshold */
static int held_key[SDL_CONTROLLER_BUTTON_MAX]; /* the key each button put down, to let go */

/* the keypad's codes by direction, counter-clockwise from east: E, NE, N, NW, W, SW, S, SE */
static const int walk_codes[8] = {23, 22, 21, 20, 27, 26, 25, 24};

void pad_update(void)
{
    int  code = 0;
    long m2   = (long)stick_x * stick_x + (long)stick_y * stick_y;
    if (m2 > (long)PAD_DEAD_ZONE * PAD_DEAD_ZONE)
    {
        /* SDL's y grows downwards; north is up */
        double a = atan2(-(double)stick_y, (double)stick_x); /* -pi to pi, 0 east */
        int    s = (int)floor(a / (M_PI / 4) + 0.5);         /* nearest of the eight */
        code     = walk_codes[(s + 8) % 8];
    }
    if (code == walk_code)
        return;
    if (walk_code)
        add_to_keybuf(walk_code | IECODE_UP_PREFIX);
    if (code)
        add_to_keybuf(code);
    walk_code = code;
}

static void fight(int who, int down)
{
    int was = fight_by;
    fight_by = down ? fight_by | who : fight_by & ~who;
    if (!was && fight_by)
        add_to_keybuf('0');
    else if (was && !fight_by)
        add_to_keybuf('0' | IECODE_UP_PREFIX);
}

/* the key for the next weapon the hero carries, before (step -1) or after (+1) the one in hand;
   0 if he carries no other */
static int weapon_key(int step)
{
    int now = anim_list[0].weapon - 1; /* 0 to 4; anything else, start from the dirk */
    if (now < 0 || now > 4)
        now = 0;
    for (int i = 1; i < 5; i++)
    {
        int w = ((now + step * i) % 5 + 5) % 5;
        if (stuff && stuff[w])
            return '1' + w;
    }
    return 0;
}

void pad_button(int button, int down)
{
    if (button < 0 || button >= SDL_CONTROLLER_BUTTON_MAX)
        return;
    if (button == SDL_CONTROLLER_BUTTON_A)
    {
        fight(1, down);
        return;
    }
    if (!down)
    {
        if (held_key[button])
            add_to_keybuf(held_key[button] | IECODE_UP_PREFIX);
        held_key[button] = 0;
        return;
    }
    int key = 0;
    switch (button)
    {
        case SDL_CONTROLLER_BUTTON_B:
            key = '?';
            break;
        case SDL_CONTROLLER_BUTTON_X:
            key = 'T';
            break;
        case SDL_CONTROLLER_BUTTON_Y:
            key = 'S';
            break;
        case SDL_CONTROLLER_BUTTON_LEFTSTICK:
            key = 'A';
            break;
        case SDL_CONTROLLER_BUTTON_RIGHTSTICK:
            key = 'Y';
            break;
        case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
            key = weapon_key(-1);
            break;
        case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
            key = weapon_key(+1);
            break;
        case SDL_CONTROLLER_BUTTON_START:
            key = ' ';
            break;
        case SDL_CONTROLLER_BUTTON_BACK:
            key = 'I';
            break;
        default:
            break;
    }
    if (key && !held_key[button])
    {
        add_to_keybuf(key);
        held_key[button] = key;
    }
}

void pad_axis(int axis, int value)
{
    switch (axis)
    {
        case SDL_CONTROLLER_AXIS_LEFTX:
            stick_x = value;
            break;
        case SDL_CONTROLLER_AXIS_LEFTY:
            stick_y = value;
            break;
        case SDL_CONTROLLER_AXIS_TRIGGERRIGHT:
            if (!r2_down && value >= PAD_TRIGGER_DOWN)
            {
                r2_down = 1;
                fight(2, 1);
            }
            else if (r2_down && value <= PAD_TRIGGER_UP)
            {
                r2_down = 0;
                fight(2, 0);
            }
            break;
        default:
            break;
    }
}

void pad_reset(void)
{
    stick_x = stick_y = 0;
    pad_update();
    if (r2_down)
    {
        r2_down = 0;
        fight(2, 0);
    }
    fight(1, 0);
    for (int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; b++)
        pad_button(b, 0);
}
