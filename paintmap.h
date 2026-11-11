// paintmap.h - painted ground under the map, a trial (see paintmap.c)
#ifndef PAINTMAP_H
#define PAINTMAP_H

#include <SDL.h>
#include <stdint.h>

extern int paintmap_enabled; /* on unless -pixelmap is on the command line */

/* paints the ground into a map page's smoothed picture: out is sr->w * Z by sr->h * Z */
void paintmap_compose(SDL_Surface * s, const SDL_Rect * sr, uint32_t * out, int Z);

/* the map's fade (day, night, going dark) as fade_page in fmain2.c gives it: percentages of
   red, green and blue, and how much of the faded green is added to blue */
void paintmap_fade(int r, int g, int b, int g2);

#endif
