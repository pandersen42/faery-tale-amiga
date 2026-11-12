// tests/limits.c: hires_record (hires.c) says in the log when it drops a record, once.
//
// Records more than MAX_DRAWS (352) frames on a page over two "frames" of play, and two records
// larger than MAX_W x MAX_H, and checks that each limit is logged exactly once. Run with
// `make test`.

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"
#include "hires.h"

#include <stdio.h>
#include <string.h>

static int count_lines(FILE * f, const char * text)
{
    char line[512];
    int  n = 0;
    rewind(f);
    while (fgets(line, sizeof line, f))
        if (strstr(line, text))
            n++;
    return n;
}

/* the game's headers declare main with arguments (fmain.h) */
int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;
    logfilep = tmpfile();
    if (!logfilep)
        return 1;

    static struct fpage page;
    static uint8_t      visible[65 * 65];
    memset(visible, 1, sizeof visible);

    for (int frame = 0; frame < 2; frame++)
    {
        hires_begin_page(&page);
        for (int k = 0; k < 360; k++)
            hires_record_sprite(&page, k, 0, k + 15, 31, visible);
        hires_record_sprite(&page, 0, 0, 64, 10, visible); /* 65 wide */
    }
    hires_begin_page(&page);
    hires_record_sprite(&page, 0, 0, 10, 64, visible); /* 65 high, on a page with room */
    fflush(logfilep);

    int full = count_lines(logfilep, "more than MAX_DRAWS");
    int big  = count_lines(logfilep, "larger than MAX_W x MAX_H");
    if (full != 1 || big != 1)
    {
        printf("FAIL limits: MAX_DRAWS logged %d times, MAX_W x MAX_H %d times (want 1 each)\n",
               full, big);
        return 1;
    }
    printf("limits: MAX_DRAWS and MAX_W x MAX_H each logged once over repeated drops\n");
    return 0;
}
