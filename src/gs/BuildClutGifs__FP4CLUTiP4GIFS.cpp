// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"

struct GIFS;

/* a palette: its color count and its size in quadwords (BuildClutTex2 has its own view) */
struct CLUT {
    u8 unknown_0x0[8];
    /* 0x08 */ u16 colorCount;
    u8 unknown_0xA[6];
    /* 0x10 */ s32 quadwordCount;
};

/* GS pixel formats */
enum {
    GS_PSMCT32 = 0
};

extern "C" {
void BuildImageGifs__FiiiiiiP4GIFS(s32, s32, s32, s32, s32, s32, GIFS *);

/* The packet that uploads a palette to a block of GS memory: an image 16 pixels wide, or 8 for a palette of 16 colors. */
void BuildClutGifs__FP4CLUTiP4GIFS(CLUT *palette, s32 block, GIFS *gifs) {
    s32 width = palette->colorCount >= 0x11U ? 0x10 : 8;
    unsigned lastColor = palette->colorCount - 1;
    BuildImageGifs__FiiiiiiP4GIFS(block, 1, GS_PSMCT32, width, (s32)((lastColor + width) & -width) / width, palette->quadwordCount, gifs);
}
}
