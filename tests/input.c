// tests/input.c: sdl_pump (sdlsubs.c) takes every event waiting, in order.
//
// Queues key presses and releases and a click on the menu, calls sdl_pump once, and reads
// back what reached the game's key buffer. Run with `make test`.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"

#include <SDL.h>
#include <stdio.h>

static void push_key(SDL_Keycode sym, int down)
{
    SDL_Event e;
    SDL_zero(e);
    e.type           = down ? SDL_KEYDOWN : SDL_KEYUP;
    e.key.state      = down ? SDL_PRESSED : SDL_RELEASED;
    e.key.keysym.sym = sym;
    SDL_PushEvent(&e);
}

static void push_button(int x, int y, int down)
{
    SDL_Event e;
    SDL_zero(e);
    e.type          = down ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP;
    e.button.button = SDL_BUTTON_LEFT;
    e.button.state  = down ? SDL_PRESSED : SDL_RELEASED;
    e.button.x      = x;
    e.button.y      = y;
    SDL_PushEvent(&e);
}

/* the game's headers declare main with arguments (fmain.h) */
int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;
    SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0)
    {
        printf("input: SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }
    SDL_PumpEvents();
    while (get_from_keybuf())
        ;

    /* five keys pressed and released, then a click on the menu's first slot: the mouse in
       window pixels, the game's pixels times 2 times the window scale (2) */
    int        want[16], n = 0;
    const char keys[]      = "12345";
    for (int i = 0; keys[i]; i++)
    {
        push_key(keys[i], 1);
        push_key(keys[i], 0);
        want[n++] = keys[i];
        want[n++] = keys[i] | IECODE_UP_PREFIX;
    }
    push_button((FTMOUSE_MENU_MIN_X + 5) * 4, (FTMOUSE_MENU_MIN_Y + 2) * 4, 1);
    push_button((FTMOUSE_MENU_MIN_X + 5) * 4, (FTMOUSE_MENU_MIN_Y + 2) * 4, 0);
    want[n++] = 'a';
    want[n++] = 'a' | IECODE_UP_PREFIX;

    sdl_pump(); /* once */

    int got[32], m = 0, k;
    while (m < 32 && (k = get_from_keybuf()) != 0)
        got[m++] = k;

    int ok = m == n;
    for (int i = 0; ok && i < n; i++)
        ok = got[i] == want[i];
    if (!ok)
    {
        printf("FAIL input: one sdl_pump gave %d codes:", m);
        for (int i = 0; i < m; i++)
            printf(" 0x%02x", got[i]);
        printf("; wanted %d:", n);
        for (int i = 0; i < n; i++)
            printf(" 0x%02x", want[i]);
        printf("\n");
        return 1;
    }
    printf("input: one sdl_pump took all %d events, in order\n", n);
    return 0;
}
