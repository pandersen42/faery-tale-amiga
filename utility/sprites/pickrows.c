// pickrows.c - copies chosen frames of a vertical strip into a new strip
//
// For painted sheets whose frames are not consecutive, such as the brothers
// falling (frames 39, 47, 55 and 63-66): pick those frames out of the
// original sheet, pack the painting against the picked strip with
// packframes.c, then pick the packed strip apart into consecutive runs for
// hires.c.
//
// Not part of the game build. From the repo root:
//   gcc -O2 $(sdl2-config --cflags) utility/sprites/pickrows.c $(sdl2-config --libs) -lSDL2_image -o /tmp/pickrows
//   /tmp/pickrows <in.png> <out.png> <frame height> <row,row,...>
// For Julian falling, with frames 16x32 and the packed strip at zoom 8 (256 high):
//   /tmp/pickrows assets/shape_0_Julian_16x32_x67.png orig.png 32 39,47,55,63,64,65,66
//   (pack julian-falling.png against orig.png with first 0, count 7, into strip.png)
//   /tmp/pickrows strip.png assets/hires/shape_0_Julian_frames_63-66.png 256 3,4,5,6

#include <SDL.h>
#include <SDL_image.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char ** argv)
{
    if (argc != 5) return 1;
    SDL_Surface * l = IMG_Load(argv[1]);
    if (!l) return 2;
    SDL_Surface * in = SDL_ConvertSurfaceFormat(l, SDL_PIXELFORMAT_ARGB8888, 0);
    int fh = atoi(argv[3]), rows[64], n = 0;
    for (char * t = strtok(argv[4], ","); t && n < 64; t = strtok(NULL, ",")) rows[n++] = atoi(t);
    SDL_Surface * out = SDL_CreateRGBSurfaceWithFormat(0, in->w, fh * n, 32, SDL_PIXELFORMAT_ARGB8888);
    SDL_SetSurfaceBlendMode(in, SDL_BLENDMODE_NONE);
    for (int i = 0; i < n; i++)
    {
        SDL_Rect s = {0, rows[i] * fh, in->w, fh}, d = {0, i * fh, in->w, fh};
        SDL_BlitSurface(in, &s, out, &d);
    }
    return IMG_SavePNG(out, argv[2]) ? 3 : 0;
}
