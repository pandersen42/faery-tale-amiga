/* shape in.png out.png: scale a square painting into Apple's icon grid
   (an 824-pixel rounded square, corner radius 185, centred on a clear 1024 canvas) */
#include <SDL.h>
#include <SDL_image.h>
#include <math.h>
int main(int argc, char **argv)
{
    (void)argc;
    SDL_Surface *src = SDL_ConvertSurfaceFormat(IMG_Load(argv[1]), SDL_PIXELFORMAT_ABGR8888, 0);
    SDL_Surface *dst = SDL_CreateRGBSurfaceWithFormat(0, 1024, 1024, 32, SDL_PIXELFORMAT_ABGR8888);
    const double body = 824, off = 100, r = 185, inset = 40; /* inset trims the painting's own white corners */
    Uint32 *s = src->pixels, *d = dst->pixels;
    for (int y = 0; y < 1024; y++)
        for (int x = 0; x < 1024; x++)
        {
            double bx = x + 0.5 - off, by = y + 0.5 - off;
            /* coverage of the rounded square, antialiased over one pixel */
            double qx = fmax(fabs(bx - body / 2) - (body / 2 - r), 0), qy = fmax(fabs(by - body / 2) - (body / 2 - r), 0);
            double a = fmin(fmax(r - hypot(qx, qy) + 0.5, 0), 1);
            if (bx < 0 || by < 0 || bx >= body || by >= body) a = 0;
            Uint32 px = 0;
            if (a > 0)
            {
                int sx = (int)(inset + bx / body * (src->w - 2 * inset)), sy = (int)(inset + by / body * (src->h - 2 * inset));
                px = s[sy * (src->pitch / 4) + sx] & 0x00ffffff;
                px |= (Uint32)(a * 255) << 24;
            }
            d[y * (dst->pitch / 4) + x] = px;
        }
    return IMG_SavePNG(dst, argv[2]);
}
