// xbr.h - pixel-art smoothing filter for the SDL display
#pragma once

#include <stdint.h>

/* scale a w x h image of 0xAARRGGBB pixels to 2w x 2h with the 2xBR filter */
void xbr2x(const uint32_t * src, int w, int h, uint32_t * dst);
