#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

#include <SDL.h>
#include <SDL_image.h>

#include "ftale.h"
#include "hires.h"
#include "testdrive.h"

#if defined(__APPLE__)
#include <sys/sysctl.h>
#include <unistd.h>
#endif

// true when a debugger is attached: the kernel marks a traced process with P_TRACED (Apple's
// own way to ask, from its technical Q&A). Elsewhere it says no, so ASSERT and CHECK never
// break outside a debugger.
/* MARK: the run log (see amigaos.h) */

int        fta_log_level = 1;
static int log_copy;        /* also to stdout */

int fta_log_is_trace(const char * text)
{
    return text && (strstr(text, "<= ") || strstr(text, "?= "));
}

void fta_log(const char * fmt, ...)
{
    va_list ap;
    if (logfilep)
    {
        va_start(ap, fmt);
        vfprintf(logfilep, fmt, ap);
        va_end(ap);
    }
    if (log_copy || !logfilep)
    {
        va_start(ap, fmt);
        vfprintf(stdout, fmt, ap);
        va_end(ap);
    }
}

void fta_log_flush(void)
{
    if (logfilep)
        fflush(logfilep);
    if (log_copy || !logfilep)
        fflush(stdout);
}

/* FTA_LOG_LEVEL and FTA_LOG_STDOUT from the environment, then the log file; without one (no
   logs/ folder, a read-only place) the log goes to stdout and the game carries on */
void fta_log_open(void)
{
    const char * level = getenv("FTA_LOG_LEVEL");
    if (level && *level >= '0' && *level <= '9')
        fta_log_level = atoi(level);
    const char * copy = getenv("FTA_LOG_STDOUT");
    log_copy          = copy && *copy && *copy != '0';

    logfilep = fopen("logs/FTA-gamerun.log", "w");
    if (!logfilep)
        fprintf(stderr, "Can't open the log logs/FTA-gamerun.log (%s): logging to stdout instead\n",
                strerror(errno));
}

int fta_debugger_attached(void)
{
#if defined(__APPLE__)
    struct kinfo_proc info;
    size_t            size   = sizeof(info);
    int               mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid()};
    info.kp_proc.p_flag      = 0;
    if (sysctl(mib, 4, &info, &size, NULL, 0) != 0)
        return 0;
    return (info.kp_proc.p_flag & P_TRACED) != 0;
#else
    return 0;
#endif
}

// AllocMem -- allocate memory given certain requirements
APTR AllocMem(uint32_t bytesize, uint32_t attributes)
{
    (void)attributes;
    void * ptr = malloc(bytesize);
    if (ptr)
    {
        memset(ptr, 0, bytesize);
    }
    RUNLOGF("%p <= exec.AllocMem(%d, 0x%x)", ptr, bytesize, attributes);
    return ptr;
}

// FreeMem -- deallocate with knowledge
void FreeMem(APTR memoryBlock, uint32_t byteSize)
{
    (void)byteSize;
    RUNLOGF("<= exec.FreeMem(%p, %d)", memoryBlock, byteSize);
    free(memoryBlock);
}

// Delay -- Delay a process for a specified time (1/50th sec)
void Delay(int32_t timeout)
{
    if (timeout > 50 && !(cheat2 || sdl_quit || sdl_screenshot))
    {
        RUNLOGF("<= Delay(%d)", timeout);
    }
    sdl_endframe();        // make sure page visible
    int waited = timeout > 0;
    while (timeout-- > 0)
    {
        sdl_pump();
        if (cheat2 || sdl_quit)
            break;
        if (!testdrive_fast())        // a test run (FTA_FAST) doesn't wait
            SDL_Delay(20);            // convert to milliseconds
    }
    if (waited)
        sdl_pace_hold();        // its next picture is shown, on the turns' clock (pace.c)
}

// IoErr -- Return extra information from the system
LONG IoErr(void)
{
    LONG res = errno;
    RUNLOGF("%d <= dos.IoErr() [%s]", res, strerror(res));
    return res;
}

// AllocRaster -- Allocate space for a bitplane.
UBYTE * AllocRaster(uint32_t width, uint32_t height)
{
    void * res = NULL;
    (void)width;
    (void)height;
    int32_t bytes = (((width + 15) >> 4) << 1) * height;
    res           = malloc(bytes);
    if (res)
    {
        memset(res, 0, bytes);
    }
    // spammy    RUNLOGF("%p <= graphics.AllocRaster(%d, %d)", res, width, height);
    return res;
}

// BltBitMap -- Move a rectangular region of bits in a BitMap.
LONG BltBitMap(struct BitMap * srcBitMap,
               int32_t         xSrc,
               int32_t         ySrc,
               struct BitMap * destBitMap,
               int32_t         xDest,
               int32_t         yDest,
               int32_t         xSize,
               int32_t         ySize,
               uint32_t        minterm,
               uint32_t        mask,
               UBYTE *         tempA)
{
    (void)minterm;
    (void)tempA;
    LONG res = 0;
    ASSERT(minterm == 0xC0);
    SDL_Rect sr = {xSrc, ySrc, xSize, ySize};
    SDL_Rect dr = {xDest, yDest, xDest + xSize, yDest + ySize};
    if ((mask & 0x1f) == 0x1f)
    {
        sdl_blitsurface8(srcBitMap->Surface, &sr, destBitMap->Surface, &dr);
    }
    else
    {
        sdl_blitsurface8_or_bitplane(srcBitMap->Surface, &sr, destBitMap->Surface, &dr, mask);
    }
    hires_page_blit(srcBitMap, xSrc, ySrc, destBitMap, xDest, yDest, xSize, ySize);

    return res;
}

// ChangeSprite( vp, s, newdata)
void ChangeSprite(struct ViewPort * vp, uint16_t width, uint16_t height, UBYTE * newData)
{
    RUNLOGF("<= graphics.ChangeSprite(%p, %d, %d, %p)", vp, width, height, newData);
    ASSERT(width == 16);

    if (sdl_cursor_image)
    {
        SDL_FreeSurface(sdl_cursor_image);
        sdl_cursor_image = NULL;
    }
    if (sdl_cursor)
    {
        SDL_FreeCursor(sdl_cursor);        // the new sprite needs a new cursor
        sdl_cursor = NULL;
    }
    sdl_cursor_image = SDL_CreateRGBSurfaceWithFormat(0, width, height, 8, SDL_PIXELFORMAT_INDEX8);
    if (!SDL_LockSurface(sdl_cursor_image))
    {
        const UBYTE * sb = newData;        // pairs of native uint16_t (sprite_data), read with memcpy
        UBYTE *    pb = sdl_cursor_image->pixels;
        //            DPRINT("cursor sprite:\n");
        for (int y = 0; y < 16; y++)
        {
            UBYTE *  pl = pb + (sdl_cursor_image->pitch * y);
            uint32_t m  = 0x8000;
            for (int x = 0; x < 16; x++)
            {
                uint16_t w0, w1;
                memcpy(&w0, sb, sizeof(w0));
                memcpy(&w1, sb + 2, sizeof(w1));
                pl[x] = ((w0 & m) ? 1 : 0) + ((w1 & m) ? 2 : 0);
                //                    DPRINTF("%c", '0' + pl[x]);
                m >>= 1;
            }
            sb += 4;
            //                DPRINT("\n");
        }
        SDL_UnlockSurface(sdl_cursor_image);
    }

    sdl_update_cursor(vp);
}

// DisownBlitter -- return blitter to free state.
void DisownBlitter(void)
{
}

// FreeColorMap -- Free the ColorMap structure and return memory
void FreeColorMap(struct ColorMap * colorMap)
{
    RUNLOGF("<= graphics.FreeColorMap(%p)", colorMap);
    free(colorMap);
}

// GetColorMap -- allocate and initialize Colormap
struct ColorMap * GetColorMap(int32_t entries)
{
    struct ColorMap * res = NULL;
    (void)entries;
    //    RUNLOGF("%p <= graphics.GetColorMap(%d)", res, entries);
    res = calloc(1, sizeof(struct ColorMap));
    return res;
}


// InitBitMap -- Initialize bit map structure with input values.
void InitBitMap(struct BitMap * bitMap,
                int32_t         depth,
                int32_t         width,
                int32_t         height,
                const char *    name)
{
    RUNLOGF("<= graphics.InitBitMap(%p, %d, %d, %d, \"%s\")", bitMap, depth, width, height, name);

    if (bitMap->Depth && bitMap->Surface)
    {
        RUNLOGF("InitBitMap: NOTE: freeing existing Surface %s", bitMap->Name);
        SDL_FreeSurface(bitMap->Surface);
    }
    memset(bitMap, 0, sizeof(struct BitMap));

    bitMap->Surface = SDL_CreateRGBSurfaceWithFormat(0, width, height, 8, SDL_PIXELFORMAT_INDEX8);
    if (bitMap->Surface)
    {
        bitMap->BytesPerRow = bitMap->Surface->pitch;
        bitMap->Rows        = height;
        bitMap->Flags       = 0;
        bitMap->Depth       = depth;
        bitMap->Name        = name;
    }
}

// Allocate and initialize a font.
struct TextFont * OpenFont(const char * fntPath, const char * pngPath)
{
    struct TextFont * font;

    FILE * f = fopen(fntPath, "rb");
    if (!f)
    {
        RUNLOGF("Unable to open: %s", fntPath);
        return NULL;
    }

    font = calloc(1, sizeof(struct TextFont));
    if (!font)
    {
        RUNLOGF("... out of memory for the font %s", fntPath);
        fclose(f);
        return NULL;
    }
    {
        const char * slash = strrchr(fntPath, '/');
        snprintf(font->Name, sizeof font->Name, "%s", slash ? slash + 1 : fntPath);
        char * dot = strrchr(font->Name, '.');
        if (dot)
            *dot = 0;
    }

    /* a short file leaves the font unusable: give up on it, rather than draw with what was
       there before (zeros, or nothing at all for the glyphs) */
    int ok = fread(&(font->LoChar), sizeof(font->LoChar), 1, f) == 1 &&
             fread(&(font->NumGlyphs), sizeof(font->NumGlyphs), 1, f) == 1 &&
             fread(&(font->BaseLine), sizeof(font->BaseLine), 1, f) == 1;

    if (ok && font->NumGlyphs)
    {
        font->Glyphs = calloc(font->NumGlyphs, sizeof(struct GlyphInfo));
        if (!font->Glyphs)
        {
            RUNLOGF("... out of memory for the glyphs of %s", fntPath);
            ok = 0;
        }
    }
    for (uint8_t i = 0; ok && i < font->NumGlyphs; ++i)
    {
        struct GlyphInfo * glyphInfo = &(font->Glyphs[i]);
        ok = fread(&(glyphInfo->LocationStart), sizeof(glyphInfo->LocationStart), 1, f) == 1 &&
             fread(&(glyphInfo->BitLength), sizeof(glyphInfo->BitLength), 1, f) == 1 &&
             fread(&(glyphInfo->Spacing), sizeof(glyphInfo->Spacing), 1, f) == 1;
    }

    fclose(f);
    if (!ok)
    {
        if (font->Glyphs)
            RUNLOGF("... %s is cut short", fntPath);
        else
            RUNLOGF("... %s is cut short or has no glyphs", fntPath);
        FreeFont(font);
        return NULL;
    }

    font->Bitmap = IMG_Load(pngPath);
    if (!font->Bitmap)
    {
        RUNLOGF("... failed: %s", SDL_GetError());
        FreeFont(font);
        return NULL;
    }

    ASSERT(font->Bitmap->format->format == SDL_PIXELFORMAT_INDEX8);
    if (!SDL_LockSurface(font->Bitmap))
    {
        UBYTE * sp = font->Bitmap->pixels;
        for (int row = 0; row < font->Bitmap->h; row++)
        {
            int     w   = font->Bitmap->w;
            UBYTE * scp = sp;
            while (w--)
            {
                *scp = *scp ? 0xFF : 0x00;
                scp++;
            }
            sp += font->Bitmap->pitch;
        }
    }

    return font;
}

// Deallocate a font.
void FreeFont(struct TextFont * font)
{
    if (font->Bitmap)
        SDL_FreeSurface(font->Bitmap);

    if (font->Glyphs)
        free(font->Glyphs);

    free(font);
}

// InitRastPort -- Initialize raster port structure
void InitRastPort(struct RastPort * port)
{
    (void)port;
    // spammy    RUNLOGF("<= graphics.InitRastPort(%p)", port);
    memset(port, 0, sizeof(struct RastPort));
    port->FgPen    = -1;
    port->DrawMode = JAM2;
}

void InitVPort(struct ViewPort * vp)
{
    (void)vp;
    RUNLOGF("<= graphics.InitVPort(%p)", vp);
    memset(vp, 0, sizeof(struct ViewPort));
}

void InitView(struct View * view)
{
    (void)view;
    RUNLOGF("<= graphics.InitView(%p)", view);
    memset(view, 0, sizeof(struct View));
}

// LoadRGB4 -- Load RGB color values from table.
void LoadRGB4(struct ViewPort * vp, UWORD * colors, int32_t count)
{
    RUNLOGF("<= graphics.LoadRGB4(%p, %p, %d)", vp, colors, count);
    DPRINT("... [");
    for (int i = 0; i < count && i < 256; i++)
    {
        vp->ColorMap->colors[i] = amiga_color(colors[i]);
        DPRINTF(" %04x", colors[i]);
    }
    DPRINT(" ]\n");
}

// BltBitMap -- Move a rectangular region of bits in a BitMap.
void Move(struct RastPort * port, int32_t x, int32_t y)
{
    (void)port;
    (void)x;
    (void)y;
    RUNLOGF("<= graphics.Move(%p, %d, %d)", port, x, y);
    port->cp_x = x;
    port->cp_y = y;
}

// OwnBlitter -- get the blitter for private usage
void OwnBlitter(void)
{
}

// RectFill -- Fill a rectangular region in a RastPort.
void RectFill(struct RastPort * port, int32_t xMin, int32_t yMin, int32_t xMax, int32_t yMax)
{
    RUNLOGF("<= graphics.RectFill(%p, %d, %d, %d, %d)", port, xMin, yMin, xMax, yMax);
    SDL_Rect dr = {xMin, yMin, xMax - xMin + 1, yMax - yMin + 1};
    SDL_FillRect(port->BitMap->Surface, &dr, port->FgPen);
    hires_fill(port->BitMap, xMin, yMin, xMax, yMax, port->FgPen);
}

// ScrollRaster -- Push bits in rectangle in raster around by dx,dy towards 0,0 inside
// rectangle.
void ScrollRaster(struct RastPort * port,
                  int32_t           dx,
                  int32_t           dy,
                  int32_t           xMin,
                  int32_t           yMin,
                  int32_t           xMax,
                  int32_t           yMax)
{
    RUNLOGF("<= graphics.ScrollRaster(%p, %d, %d, %d, %d, %d, %d)",
            port,
            dx,
            dy,
            xMin,
            yMin,
            xMax,
            yMax);

    ASSERT(dy > 0);

    SDL_Surface * s = port->BitMap->Surface;
    if (xMax >= s->w)
    {
        xMax = s->w - 1;
    }
    if (yMax >= s->h)
    {
        yMax = s->h - 1;
    }

    if (!SDL_LockSurface(s))
    {
        int16_t w  = xMax - xMin + 1;
        UBYTE * dp = (UBYTE *)s->pixels + (yMin * s->pitch) + xMin;
        UBYTE * sp = dp + (dy * s->pitch) + dx;
        for (int16_t row = yMin; row <= yMax; row++)
        {
            if ((row + dy) <= yMax)
            {
                memmove(dp, sp, w);
            }
            else
            {
                memset(dp, port->BgPen, w);
            }
            dp += s->pitch;
            sp += s->pitch;
        }
    }
    SDL_UnlockSurface(s);
    hires_scroll(port->BitMap, dx, dy, xMin, yMin, xMax, yMax, port->BgPen);
}

// SetAPen -- Set the primary pen for a RastPort.
void SetAPen(struct RastPort * port, uint32_t pen)
{
    port->FgPen = pen;
}

// SetBPen -- Set the secondary pen for a RastPort.
void SetBPen(struct RastPort * port, uint32_t pen)
{
    port->BgPen = pen;
}

// SetDrMd -- Set drawing mode for a RastPort
void SetDrMd(struct RastPort * port, uint32_t drawMode)
{
    port->DrawMode = drawMode;
}

// Set the text font and attributes in a RastPort.
void SetFont(struct RastPort * port, struct TextFont * textFont)
{
    port->Font = textFont;
}

// SetRast - Set an entire drawing area to a specified color.
void SetRast(struct RastPort * port, uint32_t pen)
{
    (void)port;
    (void)pen;
    SDL_FillRect(port->BitMap->Surface, NULL, pen);
    hires_fill(port->BitMap, 0, 0, port->BitMap->Surface->w - 1, port->BitMap->Surface->h - 1, pen);
}

// SetRGB4 -- Set one color register for this viewport.
void SetRGB4(struct ViewPort * vp, int32_t index, uint32_t red, uint32_t green, uint32_t blue)
{
    uint16_t ac                 = ((red & 0xf) << 8) | ((green & 0xf) << 4) | (blue & 0xf);
    vp->ColorMap->colors[index] = amiga_color(ac);
}

// a test's look at the text drawn (tests/text.c): where, and the characters; NULL in the game
void (*text_seen)(int32_t x, int32_t y, const char * string, uint32_t len);

// Text -- Write text characters (no formatting).
// TextBlank -- n of the font's spaces, as Text writes them in JAM2 (the background pen over
// each one's whole advance), but in the game's bitmap only: the painted letters (hires_text)
// are left alone, since a painted letter beside the blank may reach back into it (prdec's
// trailing space, before the status line's next label)
void TextBlank(struct RastPort * port, uint32_t n)
{
    if (' ' < port->Font->LoChar || ' ' >= port->Font->LoChar + port->Font->NumGlyphs)
        return;
    int advance = port->Font->Glyphs[' ' - port->Font->LoChar].Spacing;
    for (uint32_t k = 0; k < n; k++)
    {
        if (port->DrawMode != JAM1)
        {
            SDL_Rect dr = {
                port->cp_x, port->cp_y - port->Font->BaseLine, advance, port->Font->Bitmap->h};
            SDL_FillRect(port->BitMap->Surface, &dr, port->BgPen);
        }
        port->cp_x += advance;
    }
}

LONG Text(struct RastPort * port, STRPTR string, uint32_t count)
{
    ULONG res = 0;

    uint32_t len = (uint32_t)strlen(string); /* a message, never near 4 GB */
    if (len > count)
    {
        len = count;
    }
    if (text_seen)
        text_seen(port->cp_x, port->cp_y, string, len);
    RUNLOGF("... Text(%d,%d, len=%d, pen=%d/%d %s]",
            port->cp_x,
            port->cp_y,
            len,
            port->FgPen,
            port->BgPen,
            c_string(string, count < 80 ? count : 80));
    {
        unsigned char adv[256];
        int           width = 0, n = 0;
        for (uint32_t x = 0; x < len && x < sizeof adv && string[x]; x++, n++)
        {
            adv[x] = 0;
            if (string[x] >= port->Font->LoChar &&
                string[x] < port->Font->LoChar + port->Font->NumGlyphs)
                adv[x] = port->Font->Glyphs[string[x] - port->Font->LoChar].Spacing;
            width += adv[x];
        }
        hires_text(port->BitMap,
                   port->Font->Name,
                   port->cp_x,
                   port->cp_y,
                   port->cp_y - port->Font->BaseLine,
                   width,
                   port->Font->Bitmap->h,
                   string,
                   adv,
                   n,
                   port->FgPen,
                   port->BgPen);
    }
    for (uint32_t x = 0; x < len && string[x]; x++)
    {
        if (string[x] >= port->Font->LoChar &&
            string[x] < port->Font->LoChar + port->Font->NumGlyphs)
        {
            uint8_t            glyphIndex = string[x] - port->Font->LoChar;
            struct GlyphInfo * glyph      = &(port->Font->Glyphs[glyphIndex]);
            SDL_Rect           dr         = {port->cp_x,
                                             port->cp_y - port->Font->BaseLine,
                                             glyph->BitLength,
                                             port->Font->Bitmap->h};
            SDL_Rect sr = {glyph->LocationStart, 0, glyph->BitLength, port->Font->Bitmap->h};
            /* JAM2 fills each letter's whole advance with the background pen, as the Amiga
               fills the text's whole extent (a letter narrower than its advance left the old
               pixels in the gap: the status line's 20 showed through a 15); JAM1 draws the
               letter's own pixels only (the totem map's "+", map_message's words) */
            if (port->DrawMode != JAM1)
            {
                SDL_Rect box = dr;
                if (glyph->Spacing > box.w)
                    box.w = glyph->Spacing;
                SDL_FillRect(port->BitMap->Surface, &box, port->BgPen);
            }
            sdl_blitsurface8_transmask(
                port->Font->Bitmap, &sr, port->BitMap->Surface, &dr, port->FgPen);
            port->cp_x += glyph->Spacing;
        }
    }

    return res;
}

// WaitBlit -- Wait for the blitter to be finished before proceeding
void WaitBlit(void)
{
}

// EOF
