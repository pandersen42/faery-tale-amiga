// barseed.c - the status bar as it looks in the game, for painting
//
// The game shows assets/hiscreen.png with the compass's third bitplane
// replaced: from nhinor normally, and from nhivar for the pointer the hero
// is heading in. Writes the bar with the plain compass and with every
// pointer lit, in the text colours, rows doubled as the game shows them.
//
//   barseed hiscreen.png plain.png lit.png
// (barseed.sh builds it with the bitplanes taken from fsubs.c)
#include <SDL.h>
#include <SDL_image.h>
#include <stdio.h>

typedef unsigned char UBYTE;
#include "planes.h" /* nhinor and nhivar, cut from fsubs.c */

static const unsigned short textcolors[] = {0x000, 0xFFF, 0xC00, 0xF60, 0x00f, 0xc0f, 0x090,
                                            0xFF0, 0xf90, 0xf0c, 0xA50, 0xFDB, 0xEB7, 0xCCC,
                                            0x888, 0x444, 0x000, 0xDB0, 0x740, 0xC70};

static void write(SDL_Surface * bar, const UBYTE * plane, const char * out)
{
    SDL_Surface * o = SDL_CreateRGBSurfaceWithFormat(0, bar->w, bar->h * 2, 32, SDL_PIXELFORMAT_RGBA32);
    for (int y = 0; y < bar->h; y++)
        for (int x = 0; x < bar->w; x++)
        {
            int c = ((UBYTE *)bar->pixels)[y * bar->pitch + x];
            int cx = x - 567, cy = y - 15; /* where drawcompass puts it */
            if (cx >= 0 && cx < 48 && cy >= 0 && cy < 24)
            {
                int bit = plane[cy * 8 + cx / 8] & (0x80 >> (cx % 8));
                c = (c & ~4) | (bit ? 4 : 0);
            }
            unsigned short a = c < 20 ? textcolors[c] : 0;
            Uint32 rgba = 0xff000000u | (((a & 15) * 17) << 16) | ((((a >> 4) & 15) * 17) << 8) |
                          ((a >> 8) & 15) * 17;
            Uint32 * row = (Uint32 *)((Uint8 *)o->pixels + y * 2 * o->pitch);
            row[x] = rgba;
            ((Uint32 *)((Uint8 *)row + o->pitch))[x] = rgba;
        }
    IMG_SavePNG(o, out);
    SDL_FreeSurface(o);
    printf("wrote %s\n", out);
}

int main(int argc, char ** argv)
{
    if (argc != 4)
        return fprintf(stderr, "usage: barseed hiscreen.png plain.png lit.png\n"), 1;
    SDL_Surface * bar = IMG_Load(argv[1]);
    if (!bar || bar->format->format != SDL_PIXELFORMAT_INDEX8)
        return fprintf(stderr, "can't read %s\n", argv[1]), 1;
    write(bar, nhinor, argv[2]);
    write(bar, nhivar, argv[3]);
    return 0;
}
