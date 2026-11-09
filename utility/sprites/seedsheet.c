// seedsheet.c - makes a seed image for redrawing a sprite with an image generator
//
// Takes frames from one of the sprite sheets in assets/ (frames stacked top to
// bottom), enlarges them with nearest neighbour (no smoothing) and lays them out
// in a grid on plain white with wide white gutters, as CHARACTER-PROMPTS.md
// asks. The generated sheet keeps the same layout, so it can be cut apart in
// rows from the top, left to right.
//
// Not part of the game build. From the repo root:
//   gcc -O2 $(sdl2-config --cflags) utility/sprites/seedsheet.c $(sdl2-config --libs) -lSDL2_image -o /tmp/seedsheet
//   /tmp/seedsheet <sheet.png> <out.png> <frame width> <frame height> <first frame> <count> <columns> <zoom> <gutter>
// For example, Julian's eight frames walking south, four across, 8x, 96-pixel gutters:
//   /tmp/seedsheet assets/shape_0_Julian_16x32_x67.png julian-south.png 16 32 0 8 4 8 96
// The first frame can instead be a comma-separated list of frames, in the
// order to lay them out; the count is then 0, or the length of the list:
//   /tmp/seedsheet assets/shape_6_Ogre_16x32_x64.png ogre-grey-south.png 16 32 0,2,4,6 0 4 8 96

#include <SDL.h>
#include <SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FRAMES 256

int main(int argc, char ** argv)
{
    if (argc != 10)
    {
        fprintf(stderr,
                "usage: %s sheet.png out.png frame_w frame_h first count columns zoom gutter\n",
                argv[0]);
        return 1;
    }
    SDL_Surface * raw = IMG_Load(argv[1]);
    if (!raw)
    {
        fprintf(stderr, "cannot read %s: %s\n", argv[1], IMG_GetError());
        return 1;
    }
    SDL_Surface * in = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_ARGB8888, 0);
    int fw = atoi(argv[3]), fh = atoi(argv[4]), n = atoi(argv[6]);
    int cols = atoi(argv[7]), z = atoi(argv[8]), g = atoi(argv[9]);

    /* the frames to lay out: a first frame and a count, or a list */
    int frames[MAX_FRAMES];
    if (strchr(argv[5], ','))
    {
        int    listed = 0;
        char * s      = argv[5];
        while (*s && listed < MAX_FRAMES)
        {
            frames[listed++] = (int)strtol(s, &s, 10);
            if (*s == ',')
                s++;
        }
        if (n != 0 && n != listed)
        {
            fprintf(stderr, "the count is %d but %d frames are listed\n", n, listed);
            return 1;
        }
        n = listed;
    }
    else
    {
        int first = atoi(argv[5]);
        if (n > MAX_FRAMES)
            n = MAX_FRAMES;
        for (int k = 0; k < n; k++)
            frames[k] = first + k;
    }
    int bad = fw <= 0 || fh <= 0 || n <= 0 || cols <= 0 || z <= 0 || g < 0 || fw > in->w;
    for (int k = 0; k < n && !bad; k++)
        bad = frames[k] < 0 || (frames[k] + 1) * fh > in->h;
    if (bad)
    {
        fprintf(stderr, "frames out of range: the sheet is %d x %d\n", in->w, in->h);
        return 1;
    }
    int rows = (n + cols - 1) / cols;
    int W = cols * fw * z + (cols + 1) * g, H = rows * fh * z + (rows + 1) * g;

    SDL_Surface * out = SDL_CreateRGBSurfaceWithFormat(0, W, H, 32, SDL_PIXELFORMAT_ARGB8888);
    SDL_FillRect(out, NULL, 0xffffffff);
    for (int k = 0; k < n; k++)
    {
        int ox = g + (k % cols) * (fw * z + g), oy = g + (k / cols) * (fh * z + g);
        for (int y = 0; y < fh * z; y++)
        {
            const uint32_t * src = (const uint32_t *)((const uint8_t *)in->pixels +
                                                      (frames[k] * fh + y / z) * in->pitch);
            uint32_t * dst = (uint32_t *)((uint8_t *)out->pixels + (oy + y) * out->pitch);
            for (int x = 0; x < fw * z; x++)
            {
                uint32_t p = src[x / z];
                if (p >> 24) /* palette index 255 is transparent: leave the paper white */
                    dst[ox + x] = p;
            }
        }
    }
    if (IMG_SavePNG(out, argv[2]) != 0)
    {
        fprintf(stderr, "cannot write %s: %s\n", argv[2], IMG_GetError());
        return 1;
    }
    printf("%s: %d x %d, %d frames\n", argv[2], W, H, n);
    return 0;
}
