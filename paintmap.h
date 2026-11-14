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

/* for the tests (tests/kinds.c): read a kinds list in the form of assets/hires/map/kinds.txt,
   starting afresh, and ask what it holds. paintmap_load_kinds returns the rules kept;
   paintmap_rule_kind gives the kind the most particular rule gives a pixel of this colour in
   this tile of this set, textures or not, or -1 */
#include <stdio.h>
int          paintmap_load_kinds(FILE * f);
int          paintmap_kind_count(void);
const char * paintmap_kind_name(int k);
int          paintmap_kind_base(int k);
int          paintmap_kind_grain(int k);
int          paintmap_rule_kind(int set, int tile, uint32_t rgb);
int          paintmap_rule_kind_row(int set, int tile, int row, uint32_t rgb);

#endif
