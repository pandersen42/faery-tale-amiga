// pad.h - game-pad input (pad.c)
#ifndef PAD_H
#define PAD_H

/* SDL's controller button (SDL_GameControllerButton) pressed or let go */
void pad_button(int button, int down);
/* SDL's controller axis (SDL_GameControllerAxis) moved to value (-32768 to 32767; the
   triggers 0 to 32767) */
void pad_axis(int axis, int value);
/* after all the events waiting: the walk the stick now asks for (the two axes of one move
   come as two events, so it is settled once they are both in) */
void pad_update(void);
/* the pad is gone: let go of everything it holds */
void pad_reset(void);

/* the stick's dead zone and the triggers' thresholds, in SDL's axis units */
#define PAD_DEAD_ZONE    10000
#define PAD_TRIGGER_DOWN 16000
#define PAD_TRIGGER_UP   8000

#endif
