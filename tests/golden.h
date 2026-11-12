// tests/golden.h: a test's answers kept in tests/golden/<name>.txt, for characterisation tests.
//
// say() adds a line of answers; golden_check(name) compares them line by line with the file and
// counts each line as a check, reporting the first differences. With FTA_RECORD=1 it writes the
// file afresh instead, after a change that is meant (say why in the commit). Include after
// tests/headless.h and tests/t.h; define GOLDEN_MAX (lines) and GOLDEN_LEN (characters a line)
// first for more than 64 lines of 400.

#ifndef TESTS_GOLDEN_H
#define TESTS_GOLDEN_H

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef GOLDEN_MAX
#define GOLDEN_MAX 64
#endif
#ifndef GOLDEN_LEN
#define GOLDEN_LEN 400
#endif

static char golden_out[GOLDEN_MAX][GOLDEN_LEN];
static int  golden_lines;

static void say(const char * fmt, ...) __attribute__((format(printf, 1, 2)));
static void say(const char * fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    if (golden_lines < GOLDEN_MAX)
        vsnprintf(golden_out[golden_lines++], GOLDEN_LEN, fmt, ap);
    else
        T_FAIL("more than %d lines to say", GOLDEN_MAX);
    va_end(ap);
}

/* 0 if the file could be written or read; the differences are counted as failed checks */
static int golden_check(const char * name)
{
    char path[1200];
    snprintf(path, sizeof path, "%s/tests/golden/%s.txt", headless_repo, name);
    const char * record = getenv("FTA_RECORD");
    if (record && *record)
    {
        FILE * f = fopen(path, "w");
        if (!f)
            return 1;
        for (int i = 0; i < golden_lines; i++)
            fprintf(f, "%s\n", golden_out[i]);
        fclose(f);
        printf("%s: wrote %s\n", name, path);
        return 0;
    }
    FILE * f = fopen(path, "r");
    EXPECT(f != NULL);
    if (!f)
        return 1;
    static char want[GOLDEN_LEN + 2];
    int         i = 0;
    while (fgets(want, sizeof want, f))
    {
        want[strcspn(want, "\n")] = 0;
        t_checks++;
        if (i >= golden_lines)
            T_FAIL("missing: %s", want);
        else if (strcmp(want, golden_out[i]))
            T_FAIL("was  %s\n     now  %s", want, golden_out[i]);
        i++;
    }
    fclose(f);
    for (; i < golden_lines; i++)
        T_FAIL("new: %s", golden_out[i]);
    return 0;
}

#endif
