// tests/pace.c: the game's turns at 60 a second whatever the screen's refresh (pace.c).
//
// Which screens the clock keeps: none at 60 Hz, 59.94 or an unknown rate (vsync alone, as
// before), every other. Then pace.c against a pretend screen hz times a second, with no SDL: each turn
// takes 1 ms of the game's own work, a picture drawn takes 3 ms more and is shown at the next
// refresh after that (vsync), then the turn waits as pace_after says. At 60 Hz, or 59.94,
// every picture is shown and vsync keeps time; at 50 Hz one picture in six is left out, never
// two in a row; at 120 and 144 Hz each turn waits for its time; at 30 Hz every other picture
// is left out. Each rate is measured over a minute after ten seconds to settle. From the
// appletv branch's tests/input.c. Then the turns the game waits in (Delay(1) every turn the view
// doesn't scroll: a picture, 20 ms asleep, pace_hold, a second picture): at 60 Hz, vsync alone,
// they come 20 a second, and they must at 50, 120 and 144 Hz too (they came 16.7, 30 and 28.8
// with vsync alone, and 16.7, 18.8 and 18.8 when pace_hold started the clock a turn after the
// wait). Run with `make test`.

#include "pace.h"
#include "t.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

/* one picture's end of turn at hz: 1 ms of the game's work, then, if drawn, 3 ms of drawing and
   the screen's next refresh (vsync), then pace_after's wait; paced 0 is vsync alone */
static void end_turn(struct pace * p, double * now, double period, int paced)
{
    *now += 1;
    int draw = !paced || pace_draw(p, *now);
    if (draw)
        *now = ceil((*now + 3) / period) * period;
    if (paced)
        *now += pace_after(p, *now, draw);
}

/* turns a second that wait as the game's do when the view doesn't scroll */
static double idle_run(double hz, int paced)
{
    struct pace p;
    memset(&p, 0, sizeof p);
    if (paced)
        pace_screen(&p, hz);
    double now = 0, period = 1000 / hz, start = 0;
    long   turns = 0;
    while (now < 70000)
    {
        if (start == 0 && now >= 10000)
            start = now, turns = 0;
        end_turn(&p, &now, period, paced); /* Delay(1)'s picture */
        now += 20;                         /* its sleep */
        if (paced)
            pace_hold(&p, now);
        end_turn(&p, &now, period, paced); /* the turn's own picture */
        turns++;
    }
    return turns / ((now - start) / 1000);
}

/* the game's turns a second at hz; shown: pictures a second; gap: most pictures left out in a row */
static double pace_run(double hz, double * shown, int * gap)
{
    struct pace p;
    memset(&p, 0, sizeof p);
    pace_screen(&p, hz);
    double now = 0, period = 1000 / hz, start = 0;
    long   turns = 0, drawn = 0;
    int    run = 0;
    *gap       = 0;
    while (now < 70000)
    {
        if (start == 0 && now >= 10000)
            start = now, turns = drawn = 0, *gap = 0;
        now += 1;
        int draw = pace_draw(&p, now);
        if (draw)
        {
            now += 3;
            now = ceil(now / period) * period;
            drawn++, run = 0;
        }
        else if (++run > *gap)
            *gap = run;
        now += pace_after(&p, now, draw);
        turns++;
    }
    *shown = drawn / ((now - start) / 1000);
    return turns / ((now - start) / 1000);
}

int main(void)
{
    struct pace p = {0};
    EXPECT(!pace_screen(&p, 60) && !p.pacing);
    EXPECT(!pace_screen(&p, 59.94) && !p.pacing);
    EXPECT(!pace_screen(&p, 59) && !p.pacing); /* SDL rounds 59.94 down */
    EXPECT(!pace_screen(&p, 0) && !p.pacing);  /* not known: vsync, as before */
    EXPECT(pace_screen(&p, 120) && p.pacing);
    EXPECT(!pace_screen(&p, 144) && p.pacing);
    EXPECT(!pace_screen(&p, 50) && p.pacing);
    EXPECT(pace_screen(&p, 60) && !p.pacing);

    static const double rates[] = {60, 59.94, 50, 120, 144, 30};
    for (unsigned k = 0; k < sizeof rates / sizeof rates[0]; k++)
    {
        double shown;
        int    gap;
        double turns = pace_run(rates[k], &shown, &gap);
        double want  = rates[k] > 59 && rates[k] < 61 ? rates[k] : 60;
        if (fabs(turns - want) > 0.3)
            T_FAIL("pace at %.2f Hz: %.2f turns a second", rates[k], turns);
        t_checks++;
        double most = rates[k] < want ? rates[k] : want;
        if (fabs(shown - most) > 0.5)
            T_FAIL("pace at %.2f Hz: %.2f pictures a second", rates[k], shown);
        t_checks++;
        EXPECT(gap <= (rates[k] < 59 ? 1 : 0));
    }
    double at60 = idle_run(60, 0);
    EXPECT(fabs(at60 - 20) < 0.1);
    static const double idle_rates[] = {59.94, 50, 120, 144};
    for (unsigned k = 0; k < sizeof idle_rates / sizeof idle_rates[0]; k++)
    {
        double turns = idle_run(idle_rates[k], 1);
        if (fabs(turns - at60) > 0.3)
            T_FAIL("pace, waiting turns at %.2f Hz: %.2f a second, %.2f at 60 Hz",
                   idle_rates[k],
                   turns,
                   at60);
        t_checks++;
    }
    return t_done("pace",
                  "the clock only off 60 Hz; 60 turns a second at 60, 59.94, 50, 120, 144 and 30 "
                  "Hz; pictures left "
                  "out only when the screen is slower, never two in a row; the turns the "
                  "game waits in as often as at 60 Hz");
}
