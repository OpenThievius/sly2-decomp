// SPDX-License-Identifier: GPL-3.0-or-later
#include "palette.h"
#include "rgba.h"
#include "alloc.h"
struct BufferedStream;
extern "C" void ReadBufferedStreamBytes(BufferedStream *stream, int byteCount, void *destination);
extern "C" void SkipBufferedStreamBytes(void *, int);
extern "C" int IsCurrentLevelListed(int count, short *ids);
extern "C" PALETTE *PidFindInIdTableB_1ed5d0(int);
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
extern "C" void FilterColorRgba8_1ed278(RGBA *);

extern "C" void LoadPaletteFromBrx(BufferedStream *pbis, PALETTE *ppalette)
{
    ReadBufferedStreamBytes(pbis, 0x10, ppalette);
    unsigned cb = ppalette->cword * sizeof(u32);
    if (ppalette->ccond > 0) {
        short aicond[0x80];
        ReadBufferedStreamBytes(pbis, ppalette->ccond << 1, aicond);
        if (!IsCurrentLevelListed(ppalette->ccond, aicond)) {
            if (ppalette->kind != 1)
                SkipBufferedStreamBytes(pbis, cb);
            ppalette->kind = 0;
            return;
        }
    }
    if (ppalette->kind != 1) {
        PALETTE *ppaletteShared = PidFindInIdTableB_1ed5d0(ppalette->id);
        if (ppaletteShared != 0) {
            ppalette->pdata = ppaletteShared->pdata;
            SkipBufferedStreamBytes(pbis, cb);
        } else {
            ALLOCREQ request;
            request.cb = cb;
            request.cbAlign = 0x10;
            void *pvData = PvAllocSwImpl__Fi(&request);
            ppalette->pdata = (unsigned *)pvData;
            ReadBufferedStreamBytes(pbis, cb, pvData);
            for (unsigned *pdwColor = ppalette->pdata; pdwColor < ppalette->pdata + ppalette->cword; pdwColor++)
                FilterColorRgba8_1ed278((RGBA *)pdwColor);
        }
    }
    ppalette->cqw = (cb + 0xf) >> 4;
}
