// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"

struct GIFS;

/* a bitmap, as far as the upload packet reads it (bmp.h has the loader's fields) */
struct BMP {
    u8 unknown_0x0[8];
    /* 0x08 */ u16 width;
    /* 0x0A */ u16 height;
    /* 0x0C */ u8 pixelFormat;
    /* 0x0D */ u8 bufferWidth;    /* in 64 pixels */
    u8 unknown_0xE[0xA];
    /* 0x18 */ s32 quadwordCount;
};

extern "C" void BuildImageGifs__FiiiiiiP4GIFS(int, int, int, int, int, int, GIFS *);

/* The packet that uploads a bitmap's pixels to a block of GS memory. */
extern "C" void BuildBmpGifs__FP3BMPiP4GIFS(BMP *bitmap, int block, GIFS *gifs)
{
    BuildImageGifs__FiiiiiiP4GIFS(block, bitmap->bufferWidth, bitmap->pixelFormat, bitmap->width, bitmap->height, bitmap->quadwordCount, gifs);
}
