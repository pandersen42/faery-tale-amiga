/* par.h - run a loop over rows on every core (par.c) */
#ifndef PAR_H
#define PAR_H

/* fn(ctx, y0, y1) for bands of rows that together cover 0 to n-1, at once on every core where
   the system offers that (Grand Central Dispatch, on the Mac and the Apple TV), and in one call
   elsewhere or for a few rows. Returns when every band is done. fn must write only its own rows */
void par_rows(int n, void (*fn)(void * ctx, int y0, int y1), void * ctx);

#endif
