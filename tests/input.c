// tests/input.c: what sdl_pump (sdlsubs.c) makes of SDL's events.
//
// Events are pushed onto SDL's queue, sdl_pump is called once, and what reached the game is read
// back: the key buffer's codes in order, the mouse buttons (sdl_qualifier), the cheat keys
// (cheat1, cheat2) and sdl_quit. First the keyboard and the mouse: every event waiting is
// taken in one call; the number keys, the arrows and the keypad give the game's codes, down and
// up; autorepeat and keys with no code give nothing; Ctrl and Alt set the cheat flags; a click
// on the menu gives 'a' + slot; the right button is held as a qualifier; closing the window
// quits. Then a game pad (pad.c), its events pushed as a real pad's are: the left stick walks
// in eight directions with a dead zone, letting go of one direction's key before the next; A
// and R2 hold fight between them, R2 with two thresholds; the face buttons, stick presses,
// Menu and View give their keys, down and up; L1 and R1 step through the weapons the hero
// carries, wrapping, and give nothing when he carries no other; the d-pad gives nothing yet;
// and a pad taken away lets go of the walk and the fight it held. Run with `make test`.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"
#include "pad.h"
#include "t.h"

#include <SDL.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

extern int16_t sdl_qualifier; /* sdlsubs.c */
extern UBYTE * stuff;         /* fmain.c */

static void push_key(SDL_Keycode sym, int down, Uint16 mod, int repeat)
{
    SDL_Event e;
    SDL_zero(e);
    e.type           = down ? SDL_KEYDOWN : SDL_KEYUP;
    e.key.state      = down ? SDL_PRESSED : SDL_RELEASED;
    e.key.repeat     = (Uint8)repeat;
    e.key.keysym.sym = sym;
    e.key.keysym.mod = mod;
    SDL_PushEvent(&e);
}

static void push_button(int button, int x, int y, int down)
{
    SDL_Event e;
    SDL_zero(e);
    e.type          = down ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP;
    e.button.button = (Uint8)button;
    e.button.state  = down ? SDL_PRESSED : SDL_RELEASED;
    e.button.x      = x;
    e.button.y      = y;
    SDL_PushEvent(&e);
}

static void push_pad_button(int button, int down)
{
    SDL_Event e;
    SDL_zero(e);
    e.type           = down ? SDL_CONTROLLERBUTTONDOWN : SDL_CONTROLLERBUTTONUP;
    e.cbutton.button = (Uint8)button;
    e.cbutton.state  = down ? SDL_PRESSED : SDL_RELEASED;
    SDL_PushEvent(&e);
}

static void push_axis(int axis, int value)
{
    SDL_Event e;
    SDL_zero(e);
    e.type        = SDL_CONTROLLERAXISMOTION;
    e.caxis.axis  = (Uint8)axis;
    e.caxis.value = (Sint16)value;
    SDL_PushEvent(&e);
}

/* the left stick at an angle (degrees, counter-clockwise from east) and a length (0 to 1) */
static void push_stick(double degrees, double length)
{
    double r = degrees * M_PI / 180;
    push_axis(SDL_CONTROLLER_AXIS_LEFTX, (int)lround(32767 * length * cos(r)));
    push_axis(SDL_CONTROLLER_AXIS_LEFTY, (int)lround(-32767 * length * sin(r)));
}

/* the codes in the key buffer, as a string of "0x.." words, emptied */
static const char * drain(void)
{
    static char text[1024];
    int         k, n = 0;
    text[0] = 0;
    while ((k = get_from_keybuf()) != 0 && n < (int)sizeof text - 8)
        n += snprintf(text + n, sizeof text - n, "%s0x%02x", n ? " " : "", k);
    return text;
}

static const char * codes(const int * want, int n)
{
    static char text[1024];
    int         m = 0;
    text[0]       = 0;
    for (int i = 0; i < n; i++)
        m += snprintf(text + m, sizeof text - m, "%s0x%02x", m ? " " : "", want[i]);
    return text;
}

#define EXPECT_STR(got, want)                                                                   \
    do                                                                                          \
    {                                                                                           \
        const char *t_g = (got), *t_w = (want);                                                 \
        t_checks++;                                                                             \
        if (strcmp(t_g, t_w) != 0)                                                              \
            T_FAIL("got [%s], want [%s]", t_g, t_w);                                            \
    } while (0)

#define EXPECT_CODES(want, n) EXPECT_STR(drain(), codes(want, n))

/* the game's headers declare main with arguments (fmain.h) */
int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;
    logfilep = tmpfile();
    SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0)
    {
        printf("input: SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }
    SDL_PumpEvents();
    sdl_pump();
    drain();

    /* --- every event waiting, in one call, in order: five keys and a menu click (the mouse in
       window pixels, the game's pixels times 2 times the window scale, 2) --- */
    {
        int        want[16], n = 0;
        const char keys[]      = "12345";
        for (int i = 0; keys[i]; i++)
        {
            push_key(keys[i], 1, 0, 0);
            push_key(keys[i], 0, 0, 0);
            want[n++] = keys[i];
            want[n++] = keys[i] | IECODE_UP_PREFIX;
        }
        push_button(SDL_BUTTON_LEFT, (FTMOUSE_MENU_MIN_X + 5) * 4, (FTMOUSE_MENU_MIN_Y + 2) * 4, 1);
        push_button(SDL_BUTTON_LEFT, (FTMOUSE_MENU_MIN_X + 5) * 4, (FTMOUSE_MENU_MIN_Y + 2) * 4, 0);
        want[n++] = 'a';
        want[n++] = 'a' | IECODE_UP_PREFIX;
        sdl_pump(); /* once */
        EXPECT_CODES(want, n);
    }

    /* --- the menu's right column, and a lower row: 'a' + 2 * row + column --- */
    {
        int x = (FTMOUSE_MENU_MID_X + 2) * 4, y = (FTMOUSE_MENU_MIN_Y + FTMOUSE_MENU_HEIGHT + 2) * 4;
        push_button(SDL_BUTTON_LEFT, x, y, 1);
        push_button(SDL_BUTTON_LEFT, x, y, 0);
        sdl_pump();
        int want[] = {'d', 'd' | IECODE_UP_PREFIX};
        EXPECT_CODES(want, 2);
    }

    /* --- arrows, the keypad's directions and fight key, letters, the function keys --- */
    {
        SDL_Keycode syms[] = {SDLK_UP,   SDLK_DOWN, SDLK_RIGHT, SDLK_LEFT, SDLK_KP_7, SDLK_KP_8,
                              SDLK_KP_9, SDLK_KP_4, SDLK_KP_5,  SDLK_KP_6, SDLK_KP_1, SDLK_KP_2,
                              SDLK_KP_3, SDLK_KP_0, SDLK_t,     SDLK_F1,   SDLK_SPACE};
        int ft[] = {1, 2, 3, 4, 20, 21, 22, 27, 29, 23, 26, 25, 24, '0', 'T', 10, ' '};
        int want[64], n = 0;
        for (int i = 0; i < (int)(sizeof syms / sizeof syms[0]); i++)
        {
            push_key(syms[i], 1, 0, 0);
            push_key(syms[i], 0, 0, 0);
            want[n++] = ft[i];
            want[n++] = ft[i] | IECODE_UP_PREFIX;
        }
        sdl_pump();
        EXPECT_CODES(want, n);
    }

    /* --- autorepeat gives nothing; a key with no code (F11) gives nothing --- */
    push_key(SDLK_t, 1, 0, 0);
    push_key(SDLK_t, 1, 0, 1);
    push_key(SDLK_t, 1, 0, 1);
    push_key(SDLK_t, 0, 0, 0);
    push_key(SDLK_F11, 1, 0, 0);
    push_key(SDLK_F11, 0, 0, 0);
    sdl_pump();
    {
        int want[] = {'T', 'T' | IECODE_UP_PREFIX};
        EXPECT_CODES(want, 2);
    }

    /* --- Ctrl and Alt: the cheat flags follow the modifiers of the latest key --- */
    push_key(SDLK_UP, 1, KMOD_LCTRL, 0);
    sdl_pump();
    EXPECT(cheat1);
    EXPECT(!cheat2);
    push_key(SDLK_UP, 0, KMOD_LCTRL | KMOD_LALT, 0);
    sdl_pump();
    EXPECT(cheat1);
    EXPECT(cheat2);
    push_key(SDLK_UP, 1, 0, 0);
    push_key(SDLK_UP, 0, 0, 0);
    sdl_pump();
    EXPECT(!cheat1);
    EXPECT(!cheat2);
    drain();

    /* --- the right button: held as a qualifier while down, no key --- */
    push_button(SDL_BUTTON_RIGHT, 300, 300, 1);
    sdl_pump();
    EXPECT(sdl_qualifier & IEQUALIFIER_RBUTTON);
    push_button(SDL_BUTTON_RIGHT, 300, 300, 0);
    sdl_pump();
    EXPECT(!(sdl_qualifier & IEQUALIFIER_RBUTTON));
    EXPECT_STR(drain(), "");

    /* --- Ctrl+C quits, without a key; so does closing the window --- */
    sdl_quit = FALSE;
    push_key(SDLK_c, 1, KMOD_LCTRL, 0);
    sdl_pump();
    EXPECT(sdl_quit);
    EXPECT_STR(drain(), "");
    sdl_quit = FALSE;
    {
        SDL_Event e;
        SDL_zero(e);
        e.type         = SDL_WINDOWEVENT;
        e.window.event = SDL_WINDOWEVENT_CLOSE;
        SDL_PushEvent(&e);
    }
    sdl_pump();
    EXPECT(sdl_quit);
    sdl_quit = FALSE;

    /* ================= the game pad ================= */
    const int UP = IECODE_UP_PREFIX;

    /* --- the left stick: each of the eight directions, the keypad's codes; each change lets
       go of the last direction first; back to the middle lets go --- */
    {
        double angles[] = {0, 45, 90, 135, 180, 225, 270, 315};
        int    ft[]     = {23, 22, 21, 20, 27, 26, 25, 24}; /* E NE N NW W SW S SE */
        int    want[32], n = 0;
        for (int i = 0; i < 8; i++)
        {
            push_stick(angles[i], 1.0);
            sdl_pump();
            if (i)
                want[n++] = ft[i - 1] | UP;
            want[n++] = ft[i];
        }
        push_stick(0, 0);
        sdl_pump();
        want[n++] = ft[7] | UP;
        EXPECT_CODES(want, n);
    }

    /* --- the sectors are 45 degrees, centred on the directions: 22 degrees is still east,
       23 north-east; moving within a sector gives nothing more --- */
    push_stick(22, 0.9);
    push_stick(10, 0.6);
    push_stick(-20, 1.0);
    sdl_pump();
    {
        int want[] = {23};
        EXPECT_CODES(want, 1);
    }
    push_stick(23, 0.9);
    sdl_pump();
    {
        int want[] = {23 | UP, 22};
        EXPECT_CODES(want, 2);
    }
    /* --- the dead zone: inside it, nothing is held; just outside, a direction is --- */
    push_axis(SDL_CONTROLLER_AXIS_LEFTX, 0);
    push_axis(SDL_CONTROLLER_AXIS_LEFTY, 0);
    sdl_pump();
    drain();
    push_axis(SDL_CONTROLLER_AXIS_LEFTX, PAD_DEAD_ZONE - 1);
    sdl_pump();
    EXPECT_STR(drain(), "");
    push_axis(SDL_CONTROLLER_AXIS_LEFTX, PAD_DEAD_ZONE + 1);
    sdl_pump();
    push_axis(SDL_CONTROLLER_AXIS_LEFTX, 0);
    sdl_pump();
    {
        int want[] = {23, 23 | UP};
        EXPECT_CODES(want, 2);
    }
    /* out and back within one sdl_pump: settled once, so nothing */
    push_axis(SDL_CONTROLLER_AXIS_LEFTX, 32767);
    push_axis(SDL_CONTROLLER_AXIS_LEFTX, 0);
    sdl_pump();
    EXPECT_STR(drain(), "");

    /* --- fight: A held; R2 held past its threshold; held while either is --- */
    push_pad_button(SDL_CONTROLLER_BUTTON_A, 1);
    push_pad_button(SDL_CONTROLLER_BUTTON_A, 0);
    sdl_pump();
    {
        int want[] = {'0', '0' | UP};
        EXPECT_CODES(want, 2);
    }
    push_pad_button(SDL_CONTROLLER_BUTTON_A, 1);                       /* '0' down */
    push_axis(SDL_CONTROLLER_AXIS_TRIGGERRIGHT, PAD_TRIGGER_DOWN);     /* still held */
    push_pad_button(SDL_CONTROLLER_BUTTON_A, 0);                       /* R2 still holds */
    push_axis(SDL_CONTROLLER_AXIS_TRIGGERRIGHT, PAD_TRIGGER_UP + 1);   /* between: still */
    push_axis(SDL_CONTROLLER_AXIS_TRIGGERRIGHT, PAD_TRIGGER_DOWN + 99); /* already down */
    push_axis(SDL_CONTROLLER_AXIS_TRIGGERRIGHT, PAD_TRIGGER_UP);       /* let go: '0' up */
    push_axis(SDL_CONTROLLER_AXIS_TRIGGERRIGHT, PAD_TRIGGER_DOWN - 1); /* not far enough */
    sdl_pump();
    {
        int want[] = {'0', '0' | UP};
        EXPECT_CODES(want, 2);
    }

    /* --- the buttons with keys of their own, down and up --- */
    {
        int buttons[] = {SDL_CONTROLLER_BUTTON_B,         SDL_CONTROLLER_BUTTON_X,
                         SDL_CONTROLLER_BUTTON_Y,         SDL_CONTROLLER_BUTTON_LEFTSTICK,
                         SDL_CONTROLLER_BUTTON_RIGHTSTICK, SDL_CONTROLLER_BUTTON_START,
                         SDL_CONTROLLER_BUTTON_BACK};
        int keys[]    = {'?', 'T', 'S', 'A', 'Y', ' ', 'I'};
        int want[32], n = 0;
        for (int i = 0; i < 7; i++)
        {
            push_pad_button(buttons[i], 1);
            push_pad_button(buttons[i], 0);
            want[n++] = keys[i];
            want[n++] = keys[i] | UP;
        }
        sdl_pump();
        EXPECT_CODES(want, n);
    }

    /* --- the d-pad: nothing yet (it is for the panel highlight) --- */
    for (int b = SDL_CONTROLLER_BUTTON_DPAD_UP; b <= SDL_CONTROLLER_BUTTON_DPAD_RIGHT; b++)
    {
        push_pad_button(b, 1);
        push_pad_button(b, 0);
    }
    sdl_pump();
    EXPECT_STR(drain(), "");

    /* --- L1 and R1: the weapons he carries, in order, wrapping; none other, nothing --- */
    {
        UBYTE   carried[40] = {0};
        UBYTE * was         = stuff;
        stuff               = carried;
        carried[0] = carried[2] = carried[3] = 1; /* dirk, sword, bow */
        int from[] = {1, 3, 4, 1, 4};             /* the weapon in hand */
        int btn[]  = {SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,
                      SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_CONTROLLER_BUTTON_LEFTSHOULDER,
                      SDL_CONTROLLER_BUTTON_LEFTSHOULDER};
        int key[]  = {'3', '4', '1', '4', '3'};
        for (int i = 0; i < 5; i++)
        {
            anim_list[0].weapon = from[i];
            push_pad_button(btn[i], 1);
            push_pad_button(btn[i], 0);
            sdl_pump();
            int want[] = {key[i], key[i] | UP};
            EXPECT_CODES(want, 2);
        }
        memset(carried, 0, sizeof carried);
        carried[1]          = 1; /* the mace alone, in hand */
        anim_list[0].weapon = 2;
        push_pad_button(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, 1);
        push_pad_button(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, 0);
        push_pad_button(SDL_CONTROLLER_BUTTON_LEFTSHOULDER, 1);
        push_pad_button(SDL_CONTROLLER_BUTTON_LEFTSHOULDER, 0);
        sdl_pump();
        EXPECT_STR(drain(), "");
        stuff = was;
    }

    /* --- the pad taken away while walking north, fighting and holding X: all let go
       (pad_reset, which sdl_pump calls when SDL says the open pad is gone; SDL drops a pushed
       removal for a pad it never opened, so it is called here directly) --- */
    push_stick(90, 1.0);
    push_pad_button(SDL_CONTROLLER_BUTTON_A, 1);
    push_pad_button(SDL_CONTROLLER_BUTTON_X, 1);
    sdl_pump();
    drain();
    pad_reset();
    {
        int want[] = {21 | UP, '0' | UP, 'T' | UP};
        EXPECT_CODES(want, 3);
    }
    pad_reset(); /* again: nothing left to let go */
    EXPECT_STR(drain(), "");

    return t_done("input", "keys, keypad, menu clicks and buttons through one sdl_pump; repeat, "
                           "cheat flags and quitting; the pad's stick, dead zone, fight, buttons, "
                           "weapons and removal");
}
