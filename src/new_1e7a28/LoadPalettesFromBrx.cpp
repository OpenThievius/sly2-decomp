// SPDX-License-Identifier: GPL-3.0-or-later
#include "palette.h"
#include "alloc.h"
extern "C" int g_cpalette;
extern "C" PALETTE *g_apalette;
extern "C" int B_003DCF9C;
struct BufferedStream;
extern "C" u16 ReadBufferedU16(BufferedStream *stream);
extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *);
extern "C" void LoadPaletteFromBrx(BufferedStream *pbis, PALETTE *ppalette);

extern "C" void LoadPalettesFromBrx(BufferedStream *pbis)
{
    g_cpalette = ReadBufferedU16(pbis);
    ALLOCREQ request;
    request.cb = g_cpalette * sizeof(PALETTE);
    request.cbAlign = 0x10;
    g_apalette = (PALETTE *)AllocateZeroedBackMemory(&request);
    B_003DCF9C = 0;
    for (int ipalette = 0; ipalette < g_cpalette; ipalette++) {
        LoadPaletteFromBrx(pbis, &g_apalette[ipalette]);
        if (g_apalette[ipalette].kind == 1)
            B_003DCF9C += 1;
    }
    if (B_003DCF9C < g_cpalette - B_003DCF9C)
        B_003DCF9C = g_cpalette - B_003DCF9C;
}
