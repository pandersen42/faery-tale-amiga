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

/* row y of a 32-bit surface as pixels. SDL keeps a surface's pixels and pitch 4-byte aligned, so
   the row is aligned for uint32_t: the cast goes through void * to say so (-Wcast-align) */
static inline uint32_t * pixel_row(const SDL_Surface * s, int y)
{
    return (uint32_t *)(void *)((uint8_t *)s->pixels + y * s->pitch);
}

struct fpage;

/* F10 turns the painted frames on and off */
extern int hires_enabled;

/* a sprite sheet has been loaded from this file: attach any painted frames */
void hires_attach(const char * png_name, SDL_Surface * sheet);

/* for the tests (tests/frames.c): set i of the table of painted frames, its sheet's file, its
   frames and its painted strip's file; 0 past the end */
int hires_set_info(int i, const char ** sheet_file, int * first, int * count, const char ** file);

/* a page is being drawn afresh */
void hires_begin_page(struct fpage * page);

/* the painted image and the row in it for this sheet's frame, or NULL */
SDL_Surface * hires_frame(SDL_Surface * sheet, int frame, int * row);

/* a hand weapon (wframe, objects frame 32-79) held by this sheet's painted fighting frame: the
   weapon frame to draw instead, turned the way the painted forearm points, and where to draw it
   from the figure's top-left, in 1987 pixels, so its handle is in the painted fist. 0, and nothing
   changed, when the frame isn't painted or isn't in the table (then the 1987 placement stands) */
int hires_weapon(SDL_Surface * sheet, int frame, int * wframe, int * wx, int * wy);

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

/* The witch's beam in painted art: true when painted frames are on and the beam's paintings
   (assets/hires/witch_beam_1.png and _2.png) are loaded. Then witch_fx leaves the page alone
   and hires_draw lays the painting over it, turned to the page's witchdir about the witch. */
int hires_witch_beam(void);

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
void hires_page_load(const char * file, struct BitMap * bm, int x, int y, int w, int h,
                     const SDL_Palette * pal);

/* part of one bitmap has been copied to another */
void hires_page_blit(struct BitMap * src, int sx, int sy, struct BitMap * dst, int dx, int dy,
                     int w, int h);

/* a picture painted to stand for this bitmap's whole, built in, content */
void hires_page_attach(struct BitMap * bm, const char * file);

/* words, buttons and the like are drawn on this bitmap (the status bar):
   what is loaded into it becomes a painted background, and the game's
   drawing on it is followed at full resolution */
void hires_words(struct BitMap * bm);

/* the game has written text on a bitmap with the font of this name: at x and
   the baseline, filling top to top + height and width across in pen bg, each
   letter taking its advance across */
void hires_text(struct BitMap * bm, const char * font, int x, int baseline, int top, int width,
                int height, const char * s, const unsigned char * advances, int len, int fg,
                int bg);

/* the game has filled a rectangle, or scrolled one up dy rows */
void hires_fill(struct BitMap * bm, int x0, int y0, int x1, int y1, int pen);
void hires_scroll(struct BitMap * bm, int dx, int dy, int x0, int y0, int x1, int y1, int pen);

/* Typeset pages: the opening's title, the placards and the questions. The
   words the game writes on the bitmap are kept and set afresh in the painted
   letters, over the bitmap's background colour, each time it is shown;
   zx, zy are the letters' pixels to the bitmap's, k their size, and each line
   is lined up at its x, centred where the game centred it, or centred on
   centre. Until hires_typeset_end, or a picture is loaded into it. */
#define HIRES_LEFT   0
#define HIRES_OWN    1
#define HIRES_CENTRE 2
void hires_typeset(struct BitMap * bm, int zx, int zy, int align, int centre, float k);

/* a placard is shown on this page bitmap: typeset, and its border drawn this
   far (0 to 1) in this pen */
void hires_placard(struct BitMap * bm);
void hires_placard_frame(struct BitMap * bm, float done, int pen);
void hires_typeset_end(void);

/* the page's colours are faded to these percentages */
void hires_page_fade(int r, int g, int b);

/* the painted pages are done with: the bitmaps go back to other uses (not
   the attached or words ones) */
void hires_pages_end(void);
