// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "bmp.h"

struct GIFS;

void BuildImageGifs(int block, int bufferWidth, int pixelFormat, int width, int height, int quadwordCount, GIFS *gifs);

/* The packet that uploads a bitmap's pixels to a block of GS memory. */
extern "C" void BuildBmpGifs__FP3BMPiP4GIFS(BMP *bitmap, int block, GIFS *gifs)
{
    BuildImageGifs(block, bitmap->bufferWidth, bitmap->pixelFormat, bitmap->width, bitmap->height, bitmap->cqw, gifs);
}
