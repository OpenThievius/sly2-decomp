// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "bmp.h"

struct GIFS;

extern "C" void BuildImageGifs__FiiiiiiP4GIFS(int, int, int, int, int, int, GIFS *);

/* The packet that uploads a bitmap's pixels to a block of GS memory. */
extern "C" void BuildBmpGifs__FP3BMPiP4GIFS(BMP *bitmap, int block, GIFS *gifs)
{
    BuildImageGifs__FiiiiiiP4GIFS(block, bitmap->bufferWidth, bitmap->pixelFormat, bitmap->width, bitmap->height, bitmap->cqw, gifs);
}
