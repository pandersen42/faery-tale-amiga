// tests/text.c: the game's messages as the scroll shows them, pinned as they are now
// (characterisation).
//
// Starts the game headless and prints every message in the four tables of narr.c (event_msg,
// speeches, place_msg, inside_msg) through msg, as the game does: extract wraps each into lines
// and puts each brother's name where it has a %. Every line drawn is caught on its way to Text
// (amigaos.c's text_seen) and the message's lines go in one line of tests/golden/text.txt: once
// for a message without a %, once for each brother for one with. No character may be lost in
// the wrapping, which each message checks for itself. The three messages fmain.c wraps from its
// own strings, and prdec's numbers at every width, go in the file too. Set FTA_RECORD=1 to write
// the file afresh after a change that is meant (and say why in the commit).
// Run with `make test`; `make CONFIG=asan test` also checks the wrapping never writes past its
// 200-character buffer (mesbuf, fmain2.c).

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tests/headless.h"
#include "tests/t.h"
#define GOLDEN_MAX 1500
#define GOLDEN_LEN 800
#include "tests/golden.h"

extern int16_t brother;
extern int     fta_log_level;
extern char *  datanames[];
extern void    extract(char * start);
extern const size_t event_msg_size, place_msg_size, inside_msg_size, speeches_size;

/* the lines drawn since the last clear, each "/"-separated, and their characters alone */
static char shown[2000];
static char chars[2000];
static int  calls;

static void seen(int32_t x, int32_t y, const char * s, uint32_t len)
{
    (void)y;
    size_t n = strlen(shown);
    /* a line starts at the scroll's left edge (print); anything else carries on one (print_cont) */
    snprintf(shown + n, sizeof shown - n, "%s%.*s", calls == 0 ? "" : x == 16 ? " / " : "+", (int)len, s);
    n = strlen(chars);
    for (uint32_t i = 0; i < len && n + 1 < sizeof chars; i++)
        if (s[i] != ' ')
            chars[n++] = s[i];
    chars[n] = 0;
    calls++;
}

static void clear(void)
{
    shown[0] = chars[0] = 0;
    calls               = 0;
}

/* the message's characters as they should be shown: the brother's name for %, no spaces or
   line breaks. (In 1987 a forced line break (13) lost the next line's first character, "nstantly
   Julian felt much better."; fixed in extract.) */
static void expected(const char * m, char * out, size_t size)
{
    size_t n = 0;
    for (; *m && n + 1 < size; m++)
    {
        if (*m == 13)
            continue;
        else if (*m == '%')
        {
            for (const char * s = datanames[brother - 1]; *s && n + 1 < size; s++)
                if (*s != ' ')
                    out[n++] = *s;
        }
        else if (*m != ' ' && *m != 13)
            out[n++] = *m;
    }
    out[n] = 0;
}

/* one message, by each brother if it names him */
static void show(const char * label, char * table, int i, char * m)
{
    int named = strchr(m, '%') != NULL;
    for (int b = 1; b <= (named ? 3 : 1); b++)
    {
        brother = (int16_t)b;
        clear();
        if (table)
            msg(table, i);
        else
            extract(m);
        static char want[2000];
        expected(m, want, sizeof want);
        t_checks++;
        if (strcmp(chars, want))
            T_FAIL("%s %d by %s lost characters: shown \"%s\"", label, i, datanames[b - 1], shown);
        if (named)
            say("%s %d %s: %s", label, i, datanames[b - 1], shown);
        else
            say("%s %d: %s", label, i, shown);
    }
}

/* every message in a table of narr.c: strings one after another, the last followed by the
   array's own 0 */
static int show_table(const char * label, char * table, size_t size)
{
    int n = 0;
    for (size_t at = 0; at + 1 < size; n++)
    {
        show(label, table, n, table + at);
        at += strlen(table + at) + 1;
    }
    return n;
}

/* the game's headers declare main with arguments (fmain.h) */
int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;

    if (headless_start("text") != 0)
        return headless_finish(1);
    fta_log_level = 0;
    text_seen     = seen;

    int events = show_table("event", event_msg, event_msg_size);
    int speech = show_table("speech", speeches, speeches_size);
    int places = show_table("place", place_msg, place_msg_size);
    int inside = show_table("inside", inside_msg, inside_msg_size);
    /* the counts the game's calls rely on (the last of each is used in fmain.c) */
    say("messages: %d events, %d speeches, %d places, %d inside", events, speech, places, inside);

    /* fmain.c's own: the start of a line it finishes with print_cont */
    char * own[] = {"% searched the body and found", "% bought a ", "% has no keys!"};
    for (int i = 0; i < 3; i++)
        show("own", NULL, i, own[i]);

    /* no game message has 37 characters without a space, so extract's other branch, which cuts
       a line where it is full, is reached only here: a word longer than a line, first alone and
       then after the brother's name */
    char * cut[] = {"Abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz and the rest.",
                    "% Abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz end."};
    for (int i = 0; i < 2; i++)
        show("cut", NULL, i, cut[i]);

    /* prdec: the stats' and the gold's numbers, right-aligned in len characters */
    brother        = 1;
    int32_t vals[] = {0, 7, -5, 42, 999, 12345, -12345, 123456789, -123456789, 2147483647};
    for (size_t v = 0; v < sizeof vals / sizeof vals[0]; v++)
    {
        char line[200] = "", *p = line;
        for (int len = 1; len <= 9; len++)
        {
            clear();
            prdec(vals[v], len);
            p += snprintf(p, sizeof line - (size_t)(p - line), "%s[%s]", len > 1 ? " " : "", shown);
            EXPECT_EQ(strlen(shown), len);
        }
        say("prdec %d: %s", vals[v], line);
    }

    text_seen = NULL;
    if (golden_check("text") != 0)
        return headless_finish(1);
    return headless_finish(t_done("text", "every message wrapped for each brother, and prdec's numbers"));
}
