/* pace.h - the game's turns at 60 a second whatever the screen's refresh (pace.c) */
#ifndef PACE_H
#define PACE_H

#define PACE_FRAME (1000.0 / 60) /* a turn, in milliseconds: the Amiga's NTSC frame */

struct pace
{
    double due;     /* when this turn should end, in ms */
    double hz;      /* the screen's refresh as the system gives it; 0 if it doesn't */
    int    pacing;  /* the screen isn't 60 a second: turns kept by the clock */
    int    skipped; /* pictures left out in a row */
    int    held;    /* the game waited on its own: draw the next picture whatever */
};

/* the screen's refresh, hz times a second (0: unknown, taken as 60); returns 1 if that changes
   whether the turns are kept by the clock */
int pace_screen(struct pace * p, double hz);
/* whether this turn draws and shows its picture (it is left out when the turns are behind) */
int pace_draw(struct pace * p, double now);
/* after the turn, its picture shown (drew) or not: how long to wait, in ms, before the next */
double pace_after(struct pace * p, double now, int drew);
/* the game waited on its own (Delay): the next picture is shown, its turn ending on the clock's
   next tick */
void pace_hold(struct pace * p, double now);

#endif
