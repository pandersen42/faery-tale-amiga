// tests/cstring.c: c_string (sdlsubs.c), which quotes a string for the log.
//
// Its output buffer is 256 bytes: a long string of control characters (each written as \xNN,
// four bytes) used to run past it. Now the output stays inside, is quoted, and ends " ..."
// when the string was cut; quotes, \r and \b are escaped; maxlen is respected. Run with
// `make test` (the overrun showed under ASan; here the length and ending show it).

#define SDL_MAIN_HANDLED /* this test is its own program: SDL mustn't rename main */
#include "ftale.h"
#include "t.h"

#include <string.h>

int main(int argc, char ** argv)
{
    (void)argc;
    (void)argv;
    logfilep = fopen("/dev/null", "w");

    EXPECT(!strcmp(c_string("hello", 100), "\"hello\""));
    EXPECT(!strcmp(c_string("", 100), "\"\""));
    EXPECT(!strcmp(c_string("say \"hi\"\r\b", 100), "\"say \\\"hi\\\"\\r\\b\""));
    EXPECT(!strcmp(c_string("\x01\x7f\xff", 100), "\"\\x01\\x7f\\xff\""));
    EXPECT(!strcmp(c_string("abcdef", 3), "\"abc\" ..."));
    EXPECT(!strcmp(c_string("abc", 3), "\"abc\""));

    /* 300 control characters, and 300 printable ones: inside 256 bytes, cut with " ..." */
    char long_s[301];
    for (int fill = 0; fill < 2; fill++)
    {
        memset(long_s, fill ? 'x' : '\x01', 300);
        long_s[300] = '\0';
        const char * out = c_string(long_s, 1000);
        size_t       n   = strlen(out);
        EXPECT(n < 256);
        EXPECT(n > 200); /* cut near the end, not early */
        EXPECT(out[0] == '\"');
        EXPECT(n >= 5 && !strcmp(out + n - 5, "\" ..."));
    }

    return t_done("cstring", "quoting, escapes, maxlen, long strings kept inside the buffer");
}
