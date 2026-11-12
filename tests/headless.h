// tests/headless.h: starts the game with no window or sound, for the tests that need it loaded.
//
// headless_start makes a scratch folder with the game's files linked in (assets/ and game/),
// moves into it so nothing the game writes lands in the repo, and opens the game as main does
// before play. headless_finish removes the folder again; its links are removed, not followed
// (FTW_PHYS). Paths the test needs from the repo are read before the start, or built from
// headless_repo.

#ifndef TESTS_HEADLESS_H
#define TESTS_HEADLESS_H

#include <SDL.h>
#include <ftw.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

extern int open_all(void);
extern int sdl_init(void);

static char headless_repo[1024];
static char headless_dir[1100];

static int headless_remove_one(const char * path, const struct stat * st, int flag,
                               struct FTW * ftw)
{
    (void)st;
    (void)flag;
    (void)ftw;
    return remove(path);
}

/* removes the scratch folder and passes result on, for `return headless_finish(...)` */
static int headless_finish(int result)
{
    if (headless_dir[0] && chdir("/") == 0)
        nftw(headless_dir, headless_remove_one, 16, FTW_DEPTH | FTW_PHYS);
    return result;
}

/* 0 when the game is open; name goes in the scratch folder's name and the failure line */
static int headless_start(const char * name)
{
    if (!getcwd(headless_repo, sizeof headless_repo))
        return 1;
    const char * tmp = getenv("TMPDIR");
    snprintf(headless_dir, sizeof headless_dir, "%s/fta-%s-XXXXXX", tmp && *tmp ? tmp : "/tmp",
             name);
    if (!mkdtemp(headless_dir))
    {
        headless_dir[0] = 0;
        return 1;
    }
    char src[1100], dst[1200];
    const char * links[] = {"assets", "game"};
    for (int i = 0; i < 2; i++)
    {
        snprintf(src, sizeof src, "%s/%s", headless_repo, links[i]);
        snprintf(dst, sizeof dst, "%s/%s", headless_dir, links[i]);
        if (symlink(src, dst) != 0)
            return 1;
    }
    snprintf(dst, sizeof dst, "%s/logs", headless_dir);
    if (mkdir(dst, 0755) != 0 || chdir(headless_dir) != 0)
        return 1;

    SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
    SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    if (sdl_init() != 0 || open_all() != 0)
    {
        printf("%s: the game didn't start\n", name);
        return 1;
    }
    /* as main does before play: text goes to the scroll */
    rp             = &rp_text;
    rp_text.BitMap = bm_text;
    SetFont(rp, afont);
    return 0;
}

#endif
