// testdrive.h - the end-to-end test driver (testdrive.c)

#ifndef TESTDRIVE_H
#define TESTDRIVE_H

void testdrive_frame(void); /* at the top of sdl_endframe: runs the script's steps due now */
int  testdrive_fast(void);  /* FTA_FAST is set: Delay doesn't sleep */

#endif
