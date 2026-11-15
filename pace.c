/* pace.c - the game's turns at 60 a second, whatever the screen's refresh.

   The game moves one step a turn and shows each turn's picture with vsync, so it runs at the
   screen's rate: right on a 60 Hz screen, as the Amiga's NTSC one was, but double speed on a
   120 Hz one (a MacBook Pro's), 2.4 times on a 144 Hz monitor, and five-sixths on an Apple TV
   set to 50 Hz. So the screen's refresh is asked of the system (pace_screen, from sdlsubs.c,
   again when the window moves to another screen). At 60 Hz, or 59.94, nothing changes: vsync
   paces the game, as it always has. Otherwise the turns are kept by the clock: a turn that ends
   early waits for its time (a fast screen), and a turn that starts more than half a turn late
   leaves its picture out, up to four in a row, so the game catches up (a slow screen: at
   50 Hz, one picture in six). Far behind (a load), the clock starts again rather than racing
   to catch up.

   The appletv branch, where this began, guessed the refresh from the gaps between pictures.
   On a Mac's 60 Hz screen they jitter by a millisecond or more either way, which tipped it into
   the clock; and kept by the clock it never came back: there the game took 40% longer.

   After the game waits on its own (Delay, as it does every turn the view doesn't scroll), the
   next picture is shown and its turn ends on the next tick of a 60 Hz grid kept in step with
   the turns before, where a 60 Hz screen's vsync would end it: so those turns, too, come as
   often as at 60 Hz. Started a whole turn after the wait, they were a sixth slower. */
#include "pace.h"

#include <math.h>

int pace_screen(struct pace * p, double hz)
{
    int was   = p->pacing;
    p->hz     = hz;
    p->pacing = hz >= 1 && fabs(hz - 60) > 1;
    return p->pacing != was;
}

int pace_draw(struct pace * p, double now)
{
    if (!p->pacing || p->held || now <= p->due - PACE_FRAME / 2 || p->skipped >= 4)
    {
        p->skipped = 0;
        return 1;
    }
    p->skipped++;
    return 0;
}

double pace_after(struct pace * p, double now, int drew)
{
    (void)drew;
    double wait = 0;
    if (!p->pacing || now > p->due + 250)
        p->due = now + PACE_FRAME; /* vsync keeps time, or far behind: from now on */
    else
    {
        if (now < p->due - 1)
            wait = p->due - now;
        p->due += PACE_FRAME;
    }
    p->held = 0;
    return wait;
}

void pace_hold(struct pace * p, double now)
{
    p->held = 1;
    if (now > p->due) /* the grid's next tick */
        p->due += PACE_FRAME * ceil((now - p->due) / PACE_FRAME);
    if (p->due - now > PACE_FRAME * 2) /* out of step (a first wait, a long one): from now on */
        p->due = now + PACE_FRAME;
}
