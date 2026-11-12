// tests/t.h: the few checks the unit tests share.
//
// Each test is its own program (tests/<name>.c, run by `make test`). It counts its checks with
// EXPECT and EXPECT_EQ, prints the first failures as "FAIL ..." lines, and ends with
// `return t_done("name", "what was checked")`, which prints the "name: ..." line `make test`
// shows and returns non-zero if anything failed. The names avoid CHECK and ASSERT, which
// amigaos.h defines.

#ifndef TESTS_T_H
#define TESTS_T_H

#include <stdio.h>

static int t_checks, t_failures;

#define T_FAIL(...)                                                                             \
    do                                                                                          \
    {                                                                                           \
        if (t_failures++ < 20)                                                                  \
        {                                                                                       \
            printf("FAIL %s:%d: ", __FILE__, __LINE__);                                         \
            printf(__VA_ARGS__);                                                                \
            printf("\n");                                                                       \
        }                                                                                       \
    } while (0)

#define EXPECT(cond)                                                                            \
    do                                                                                          \
    {                                                                                           \
        t_checks++;                                                                             \
        if (!(cond))                                                                            \
            T_FAIL("%s", #cond);                                                                \
    } while (0)

#define EXPECT_EQ(got, want)                                                                    \
    do                                                                                          \
    {                                                                                           \
        long long t_got = (long long)(got), t_want = (long long)(want);                         \
        t_checks++;                                                                             \
        if (t_got != t_want)                                                                    \
            T_FAIL("%s is %lld (0x%llx), want %lld (0x%llx)", #got, t_got,                      \
                   (unsigned long long)t_got, t_want, (unsigned long long)t_want);              \
    } while (0)

static int t_done(const char * name, const char * what)
{
    if (t_failures)
    {
        printf("%s: %d of %d checks failed\n", name, t_failures, t_checks);
        return 1;
    }
    printf("%s: all %d checks passed (%s)\n", name, t_checks, what);
    return 0;
}

#endif
