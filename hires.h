// hires.h - high-resolution replacements for sprite frames
//
// A sprite sheet's frames can be replaced by painted frames at a higher
// resolution (see CHARACTER-PROMPTS.md and utility/sprites/packframes.c). The
// game still places and masks sprites in its low-resolution page bitmaps; a
// replaced frame is not drawn there but recorded, with which of its pixels the
// scenery leaves visible, and drawn over the play area when the page is shown.
#pragma once

#include <SDL.h>
#include <stdint.h>

struct fpage;

/* F10 turns the painted frames on and off */
extern int hires_enabled;

/* a sprite sheet has been loaded from this file: attach any painted frames */
void hires_attach(const char * png_name, SDL_Surface * sheet);

/* a page is being drawn afresh */
void hires_begin_page(struct fpage * page);

/* the painted image and the row in it for this sheet's frame, or NULL */
SDL_Surface * hires_frame(SDL_Surface * sheet, int frame, int * row);

/* record a painted frame drawn on the page: the frame's top-left in page
   pixels, the clipped rectangle drawn, and the visible pixels (1 = shown),
   one byte per page pixel of that rectangle, row by row */
void hires_record(struct fpage * page, SDL_Surface * img, int row, int fx, int fy, int x0, int y0,
                  int x1, int y1, const uint8_t * visible);

/* whether a painted frame recorded on the page overlaps this rectangle */
int hires_overlaps(struct fpage * page, int x0, int y0, int x1, int y1);

/* record an ordinary sprite drawn after a painted frame it overlaps, so it is
   drawn over the painted frame too and keeps the game's drawing order: its
   palette indices, 255 where nothing was drawn, laid out as for hires_record */
void hires_record_sprite(struct fpage * page, int x0, int y0, int x1, int y1,
                         const uint8_t * pixels);

/* draw the painted frames recorded for the page whose bitmap is shown, after
   the page itself: sr is the part of the bitmap shown, dr where it is drawn */
void hires_draw(SDL_Renderer * r, SDL_Surface * page_surface, const SDL_Rect * sr,
                const SDL_Rect * dr);

/* Painted pages: full pictures loaded with unpack_png (the opening's book)
   can be replaced by painted ones in assets/hires/ of the same name, at
   HIRES_PAGE_Z times the size. Each bitmap they are loaded into keeps a
   painted copy that follows it through BltBitMap, and is drawn over it when
   it is shown, until hires_pages_end. */
#define HIRES_PAGE_Z 4

struct BitMap;

/* a picture from this file has been loaded into the bitmap at x, y */
void hires_page_load(const char * file, struct BitMap * bm, int x, int y, int w, int h);

/* part of one bitmap has been copied to another */
void hires_page_blit(struct BitMap * src, int sx, int sy, struct BitMap * dst, int dx, int dy,
                     int w, int h);

/* the page's colours are faded to these percentages */
void hires_page_fade(int r, int g, int b);

/* the painted pages are done with: the bitmaps go back to other uses */
void hires_pages_end(void);
