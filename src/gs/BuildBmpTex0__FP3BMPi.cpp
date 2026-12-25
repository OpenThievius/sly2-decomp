// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"

/* the GS's TEX0 register: a texture's base block, width in 64 pixels, pixel format, log2 size and whether its alpha is used */
struct TEX0 {
    u64 tbp0 : 14;
    u64 tbw : 6;
    u64 psm : 6;
    u64 tw : 4;
    u64 th : 4;
    u64 tcc : 1;
    u64 rest : 29;
};

struct BMP {
    u8 unknown_0x0[8];
    /* 0x08 */ u16 width;
    /* 0x0A */ u16 height;
    /* 0x0C */ u8 pixelFormat;
    /* 0x0D */ u8 bufferWidth;
    u8 unknown_0xE[0x12];
    /* 0x20 */ TEX0 tex0;
};

extern "C" unsigned NLog2__FUi(unsigned);

/* The texture register of a bitmap placed at a block of GS memory. */
void BuildBmpTex0__FP3BMPi(BMP *bitmap, int block)
{
    bitmap->tex0.tbp0 = block;
    bitmap->tex0.tbw = bitmap->bufferWidth;
    bitmap->tex0.psm = bitmap->pixelFormat;
    bitmap->tex0.tw = NLog2__FUi(bitmap->width);
    bitmap->tex0.th = NLog2__FUi(bitmap->height);
    bitmap->tex0.tcc = 1;
}
