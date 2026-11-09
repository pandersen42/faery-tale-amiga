// itemseed.c - a seed image of one object from a sprite sheet, for painting
//
// Many object frames hold two small items, one in the top half and one in the
// bottom half, which the game shows on their own (see paintitems.sh). This
// draws one frame, or one half of it, enlarged without smoothing and centred
// on a white square, ready to be softened and painted over.
//
// Not part of the game build. From the repo root:
//   gcc -O2 $(sdl2-config --cflags) utility/sprites/itemseed.c $(sdl2-config --libs) -lSDL2_image -o /tmp/itemseed
//   /tmp/itemseed <sheet.png> <frame w> <frame h> <frame> <full|top|bottom> <zoom> <size> <out.png>

#include <SDL.h>
#include <SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char ** argv)
{
    if (argc != 9)
    {
        fprintf(stderr, "usage: %s sheet.png frame_w frame_h frame full|top|bottom zoom size out.png\n",
                argv[0]);
        return 1;
    }
    SDL_Surface * raw = IMG_Load(argv[1]);
    if (!raw)
    {
        fprintf(stderr, "cannot read %s: %s\n", argv[1], IMG_GetError());
        return 1;
    }
    SDL_Surface * sheet = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_ARGB8888, 0);
    int fw = atoi(argv[2]), fh = atoi(argv[3]), frame = atoi(argv[4]);
    int z = atoi(argv[6]), size = atoi(argv[7]);
    int y0 = 0, h = fh;
    if (!strcmp(argv[5], "top"))
        h = fh / 2;
    else if (!strcmp(argv[5], "bottom"))
        y0 = fh / 2, h = fh / 2;
    else if (strcmp(argv[5], "full"))
    {
        fprintf(stderr, "part must be full, top or bottom\n");
        return 1;
    }
    if (fw <= 0 || fh <= 0 || z <= 0 || fw * z > size || h * z > size || (frame + 1) * fh > sheet->h)
    {
        fprintf(stderr, "bad arguments\n");
        return 1;
    }
    SDL_Surface * out = SDL_CreateRGBSurfaceWithFormat(0, size, size, 32, SDL_PIXELFORMAT_ARGB8888);
    SDL_FillRect(out, NULL, 0xffffffff);
    int ox = (size - fw * z) / 2, oy = (size - h * z) / 2;
    for (int y = 0; y < h * z; y++)
        for (int x = 0; x < fw * z; x++)
        {
            uint32_t p = ((uint32_t *)((uint8_t *)sheet->pixels +
                                       (frame * fh + y0 + y / z) * sheet->pitch))[x / z];
            if (p >> 24)
                ((uint32_t *)((uint8_t *)out->pixels + (oy + y) * out->pitch))[ox + x] =
                    p | 0xff000000;
        }
    if (IMG_SavePNG(out, argv[8]))
    {
        fprintf(stderr, "cannot write %s: %s\n", argv[8], IMG_GetError());
        return 1;
    }
    return 0;
}
