// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "bmp.h"
void BuildImageGifs(int block, int bufferWidth, int pixelFormat, int width, int height, int quadwordCount, GIFS *gifs);

struct GIFS;


/* GS pixel formats */
enum {
    GS_PSMCT32 = 0
};

extern "C" {


/* The packet that uploads a palette to a block of GS memory: an image 16 pixels wide, or 8 for a palette of 16 colors. */
void BuildClutGifs__FP4CLUTiP4GIFS(CLUT *palette, s32 block, GIFS *gifs) {
    s32 width = palette->colorCount > 0x10 ? 0x10 : 8;
    unsigned lastColor = palette->colorCount - 1;
    BuildImageGifs(block, 1, GS_PSMCT32, width, (s32)((lastColor + width) & -width) / width, palette->cb2, gifs);
}
}
