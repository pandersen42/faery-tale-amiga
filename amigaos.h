// Xark - Extremely cut down functions needed from Amiga OS

#if !defined(AMIGAOS_H)
#define AMIGAOS_H

#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>
#include <SDL_image.h>

// Log messages. Built in unless -DFTA_LOG=0; off, each still type-checks its arguments, so a
// variable used only in a log line doesn't become an unused-variable error under -Werror.
//
// At run time FTA_LOG_LEVEL (environment) says how much is written:
//   0  problems only (failed ASSERTs and CHECKs, start-up errors)
//   1  events: RUNLOG and RUNLOGF lines (the default)
//   2  traces too: every call's "<= function(...)" or "?= function(...)" line, and the
//      DPRINT/DPRINTF render lines
// Lines go to logs/FTA-gamerun.log, or to stdout if that can't be opened; FTA_LOG_STDOUT=1
// copies them to stdout as well. The file is flushed once a frame (and on problems and exit),
// not after every line.
#ifndef FTA_LOG
#define FTA_LOG 1
#endif

extern FILE * logfilep;
extern int    fta_log_level;

// a format or message that traces a call: "<= newx(...)", "%d <= rand()", "?= doorfind(...)"
int  fta_log_is_trace(const char * text);
void fta_log(const char * fmt, ...) __attribute__((format(printf, 1, 2)));
void fta_log_open(void);
void fta_log_flush(void);

#if FTA_LOG
#define RUNLOG(msg)                                                                                \
    do                                                                                             \
    {                                                                                              \
        if (fta_log_level >= 2 || (fta_log_level == 1 && !fta_log_is_trace(msg)))                 \
            fta_log("%s\n", msg);                                                                  \
    } while (0)
#define RUNLOGF(fmtmsg, ...)                                                                       \
    do                                                                                             \
    {                                                                                              \
        if (fta_log_level >= 2 || (fta_log_level == 1 && !fta_log_is_trace(fmtmsg)))              \
            fta_log(fmtmsg "\n", ##__VA_ARGS__);                                                   \
    } while (0)
#define DPRINT(msg)                                                                                \
    do                                                                                             \
    {                                                                                              \
        if (fta_log_level >= 2)                                                                    \
            fta_log("%s", msg);                                                                    \
    } while (0)
#define DPRINTF(fmtmsg, ...)                                                                       \
    do                                                                                             \
    {                                                                                              \
        if (fta_log_level >= 2)                                                                    \
            fta_log(fmtmsg, ##__VA_ARGS__);                                                        \
    } while (0)
#else
#define RUNLOG(msg)                                                                                \
    do                                                                                             \
    {                                                                                              \
        if (0)                                                                                     \
            fprintf(stdout, "%s\n", msg);                                                          \
    } while (0)
#define RUNLOGF(fmtmsg, ...)                                                                       \
    do                                                                                             \
    {                                                                                              \
        if (0)                                                                                     \
            fprintf(stdout, fmtmsg "\n", ##__VA_ARGS__);                                           \
    } while (0)
#define DPRINT(msg)                                                                                \
    do                                                                                             \
    {                                                                                              \
        if (0)                                                                                     \
            fprintf(stdout, "%s", msg);                                                            \
    } while (0)
#define DPRINTF(fmtmsg, ...)                                                                       \
    do                                                                                             \
    {                                                                                              \
        if (0)                                                                                     \
            fprintf(stdout, fmtmsg, ##__VA_ARGS__);                                                \
    } while (0)
#endif

#if __has_builtin(__builtin_debugtrap)
#define DEBUGBREAK() __builtin_debugtrap()
#else
#define DEBUGBREAK() __asm__ __volatile__("int3")
#endif

#define __debugbreak() DEBUGBREAK()

// true when a debugger (lldb, Xcode) is attached; outside one, a break instruction would kill
// the game with SIGTRAP, so ASSERT and CHECK break only when this says so (amigaos.c)
int fta_debugger_attached(void);

// writes "<what> FAILED: file:line: function(): <what>(expression);" to the log and stderr,
// at every log level, and flushes the log
#define FTA_REPORT_FAILURE(what, text)                                                             \
    do                                                                                             \
    {                                                                                              \
        fta_log(what " FAILED: %s:%d: %s(): " what "(%s);\n", __FILE__, __LINE__, __FUNCTION__,   \
                text);                                                                             \
        fprintf(stderr, what " FAILED: %s:%d: %s(): " what "(%s);\n", __FILE__, __LINE__,         \
                __FUNCTION__, text);                                                               \
        fta_log_flush();                                                                           \
    } while (0)

// Debug assertions. A failure is logged; in a debugger it stops there, outside one the game
// carries on. With -DNDEBUG they're off: the expression isn't evaluated, only type-checked.
#ifndef NDEBUG
#define ASSERT(e)                                                                                  \
    do                                                                                             \
    {                                                                                              \
        if (!(e))                                                                                  \
        {                                                                                          \
            FTA_REPORT_FAILURE("ASSERT", #e);                                                      \
            if (fta_debugger_attached())                                                           \
                __debugbreak();                                                                    \
        }                                                                                          \
    } while (0)
#else
#define ASSERT(e)                                                                                  \
    do                                                                                             \
    {                                                                                              \
        (void)sizeof(e);                                                                           \
    } while (0)
#endif

// Things the game can't go on without, such as reading its data files (always performed, in
// every build). A failure is logged; in a debugger it stops there, and otherwise the game
// says what failed on stderr and quits with exit code 1, rather than crashing later.
#define CHECK(chk)                                                                                 \
    do                                                                                             \
    {                                                                                              \
        if (!(chk))                                                                                \
        {                                                                                          \
            FTA_REPORT_FAILURE("CHECK", #chk);                                                     \
            if (fta_debugger_attached())                                                           \
                __debugbreak();                                                                    \
            fprintf(stderr,                                                                        \
                    "The Faery Tale Adventure can't go on: %s failed (%s:%d). See the log in "     \
                    "logs/.\n",                                                                    \
                    #chk, __FILE__, __LINE__);                                                     \
            exit(1);                                                                               \
        }                                                                                          \
    } while (0)

#define NUM_ELEMENTS(a) (sizeof(a) / sizeof(a[0]))

// SDL things
extern struct SDL_Surface *  sdl_cursor_image;
extern struct SDL_Cursor *   sdl_cursor;
extern struct SDL_Renderer * sdl_renderer;

// exec
typedef void *   APTR;   /* 32-bit untyped pointer */
typedef int32_t  LONG;   /* signed 32-bit quantity */
typedef uint32_t ULONG;  /* unsigned 32-bit quantity */
typedef int16_t  WORD;   /* signed 16-bit quantity */
typedef uint16_t UWORD;  /* unsigned 16-bit quantity */
typedef int8_t   BYTE;   /* signed 8-bit quantity */
typedef uint8_t  UBYTE;  /* unsigned 8-bit quantity */
typedef char *   STRPTR; /* string pointer (NULL terminated) */
typedef int16_t  SHORT;  /* signed 16-bit quantity (use WORD) */
typedef uint16_t USHORT; /* unsigned 16-bit quantity (use UWORD) */
typedef int16_t  BOOL;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#define MEMF_CHIP  (1L << 1)
#define MEMF_CLEAR (1L << 16) /* AllocMem: NULL out area before return */

APTR AllocMem(uint32_t bytesize, uint32_t attributes);
void FreeMem(APTR memoryBlock, uint32_t byteSize);

// input
#define IECODE_UP_PREFIX       0x80
#define IEQUALIFIER_MIDBUTTON  0x1000
#define IEQUALIFIER_RBUTTON    0x2000
#define IEQUALIFIER_LEFTBUTTON 0x4000

// Gfx
#define JAM1       0 /* jam 1 color into raster */
#define JAM2       1 /* jam 2 colors into raster */
#define COMPLEMENT 2 /* XOR bits into raster */
#define INVERSVID  4 /* inverse video for drawing modes */

#define VP_HIDE 0x2000
#define SPRITES 0x4000
#define HIRES   0x8000

struct BitMap
{
    UWORD         BytesPerRow;
    UWORD         Rows;
    UBYTE         Flags;
    UBYTE         Depth;
    const char *  Name;
    SDL_Surface * Surface;
};

struct RastPort
{
    struct Layer *    Layer;
    struct BitMap *   BitMap;
    BYTE              FgPen;      /* foreground pen for this raster */
    BYTE              BgPen;      /* background pen  */
    BYTE              DrawMode;   /* drawing mode for fill, lines, and text */
    WORD              cp_x, cp_y; /* current pen position */
    struct TextFont * Font;       /* current font address */
};

#define NUM_AMIGA_COLORS 32

struct ColorMap
{
    SDL_Color colors[NUM_AMIGA_COLORS];
};

struct RasInfo /* used by callers to and InitDspC() */
{
    struct RasInfo * Next;
    struct BitMap *  BitMap;
    WORD             RxOffset, RyOffset; /* scroll offsets in this BitMap */
};

struct ViewPort
{
    struct ViewPort * Next;
    struct ColorMap * ColorMap;
    struct RasInfo *  RasInfo;
    WORD              DWidth, DHeight;
    WORD              DxOffset, DyOffset;
    UWORD             Modes;
};

struct View
{
    struct ViewPort * ViewPort;
};

struct GlyphInfo
{
    uint16_t LocationStart;
    uint8_t  BitLength;
    uint8_t  Spacing;
};

struct TextFont
{
    char               Name[32]; /* its file's name without .fnt, for painted letters */
    uint8_t            LoChar;
    uint8_t            NumGlyphs;
    uint8_t            BaseLine;
    SDL_Surface *      Bitmap;
    struct GlyphInfo * Glyphs;
};

UBYTE * AllocRaster(uint32_t width, uint32_t height);
void    InitRastPort(struct RastPort * rp);
LONG    BltBitMap(struct BitMap * srcBitMap,
                  int32_t         xSrc,
                  int32_t         ySrc,
                  struct BitMap * destBitMap,
                  int32_t         xDest,
                  int32_t         yDest,
                  int32_t         xSize,
                  int32_t         ySize,
                  uint32_t        minterm,
                  uint32_t        mask,
                  UBYTE *         tempA);
void    ChangeSprite(struct ViewPort * vp, uint16_t width, uint16_t height, UBYTE * newData);
void    DisownBlitter(void);
void    FreeColorMap(struct ColorMap * colorMap);
struct ColorMap * GetColorMap(int32_t entries);
void              InitBitMap(struct BitMap * bitMap,
                             int32_t         depth,
                             int32_t         width,
                             int32_t         height,
                             const char *    name);
struct TextFont * OpenFont(const char * fntPath, const char * pngPath);
void              FreeFont(struct TextFont * font);
void              InitRastPort(struct RastPort * rp);
void              InitVPort(struct ViewPort * vp);
void              InitView(struct View * view);
void              LoadRGB4(struct ViewPort * vp, UWORD * colors, int32_t count);
void              Move(struct RastPort * rp, int32_t x, int32_t y);
void              OwnBlitter(void);
void RectFill(struct RastPort * rp, int32_t xMin, int32_t yMin, int32_t xMax, int32_t yMax);
void ScrollRaster(struct RastPort * rp,
                  int32_t           dx,
                  int32_t           dy,
                  int32_t           xMin,
                  int32_t           yMin,
                  int32_t           xMax,
                  int32_t           yMax);
void SetAPen(struct RastPort * rp, uint32_t pen);
void SetBPen(struct RastPort * rp, uint32_t pen);
void SetDrMd(struct RastPort * rp, uint32_t drawMode);
void SetFont(struct RastPort * rp, struct TextFont * textFont);
void SetRast(struct RastPort * rp, uint32_t pen);
void SetRGB4(struct ViewPort * vp, int32_t index, uint32_t red, uint32_t green, uint32_t blue);
LONG Text(struct RastPort * rp, STRPTR string, uint32_t count);
void TextBlank(struct RastPort * rp, uint32_t n);
extern void (*text_seen)(int32_t x, int32_t y, const char * string, uint32_t len); /* tests */
void WaitBlit(void);

// dos
void Delay(int32_t timeout);
LONG IoErr(void);

#endif
