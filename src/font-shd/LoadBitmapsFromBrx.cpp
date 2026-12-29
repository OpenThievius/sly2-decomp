// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "bmp.h"
class BufferedStream;
extern "C" int g_cbmp;
extern "C" BMP *g_abmp;
extern "C" int g_cbmpUploadMax;
extern "C" u16 ReadBufferedU16(BufferedStream *stream);
extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *);
extern "C" void LoadBitmap(BufferedStream *stream, BMP *bitmap);

/* Loads the bitmap table (g_cbmp entries at g_abmp), then leaves in g_cbmpUploadMax the larger of the number of bitmaps of
   bmpk 1 and the number of the others. */
extern "C" void LoadBitmapsFromBrx(BufferedStream *pbis)
{
    g_cbmp = ReadBufferedU16(pbis);
    ALLOCREQ request;
    request.cb = g_cbmp * sizeof(BMP);
    request.cbAlign = 0x10;
    g_abmp = (BMP *)AllocateZeroedBackMemory(&request);
    g_cbmpUploadMax = 0;
    for (int ibmp = 0; ibmp < g_cbmp; ibmp++) {
        LoadBitmap(pbis, &g_abmp[ibmp]);
        if (g_abmp[ibmp].bmpk == 1)
            g_cbmpUploadMax += 1;
    }
    if (g_cbmpUploadMax < g_cbmp - g_cbmpUploadMax)
        g_cbmpUploadMax = g_cbmp - g_cbmpUploadMax;
}
