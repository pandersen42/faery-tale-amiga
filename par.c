/* par.c - run a loop over rows on every core (par.h)
 *
 * The painted map (paintmap.c paintmap_compose) and the 2xBR filter (xbr.c) work out each output
 * row from the frame alone, and took most of each picture's time on one core: 20 ms or so on
 * the 2017 Apple TV 4K, too slow for 60 pictures a second. Split into bands, one a core, they
 * make the same pixels in a fraction of the time. */
#include "par.h"

#if defined(__APPLE__)
#include <dispatch/dispatch.h>

#define BANDS 16 /* more bands than cores, so a slow band doesn't hold up the rest */

struct job
{
    int n;
    void (*fn)(void *, int, int);
    void * ctx;
};

static void band(void * p, size_t i)
{
    struct job * j  = p;
    int          y0 = (int)(j->n * i / BANDS), y1 = (int)(j->n * (i + 1) / BANDS);
    if (y1 > y0)
        j->fn(j->ctx, y0, y1);
}

void par_rows(int n, void (*fn)(void * ctx, int y0, int y1), void * ctx)
{
    if (n < BANDS * 4)
    {
        fn(ctx, 0, n);
        return;
    }
    struct job j = {n, fn, ctx};
    dispatch_apply_f(BANDS, DISPATCH_APPLY_AUTO, &j, band);
}

#else

void par_rows(int n, void (*fn)(void * ctx, int y0, int y1), void * ctx)
{
    fn(ctx, 0, n);
}

#endif
