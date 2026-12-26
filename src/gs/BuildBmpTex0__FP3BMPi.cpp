// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bmp.h"


extern "C" unsigned NLog2__FUi(unsigned);

/* The texture register of a bitmap placed at a block of GS memory. */
void BuildBmpTex0__FP3BMPi(BMP *bitmap, int block)
{
    bitmap->tex0Fields.tbp0 = block;
    bitmap->tex0Fields.tbw = bitmap->bufferWidth;
    bitmap->tex0Fields.psm = bitmap->pixelFormat;
    bitmap->tex0Fields.tw = NLog2__FUi(bitmap->width);
    bitmap->tex0Fields.th = NLog2__FUi(bitmap->height);
    bitmap->tex0Fields.tcc = 1;
}
