// SPDX-License-Identifier: GPL-3.0-or-later
#include "palette.h"
#include "alloc.h"
extern "C" void ReadBufferedStreamBytes(void *, int, void *);
extern "C" void SkipBufferedStreamBytes(void *, int);
extern "C" int IsCurrentLevelListed(int, void *);
extern "C" PALETTE *PidFindInIdTableB_1ed5d0(int);
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
extern "C" void FilterColorRgba8_1ed278(unsigned *);

extern "C" void func_001EA8A8(void *pbis, PALETTE *ppalette)
{
    ReadBufferedStreamBytes(pbis, 0x10, ppalette);
    unsigned cb = ppalette->cword * 4;
    if (ppalette->ccond > 0) {
        short aicond[0x80];
        ReadBufferedStreamBytes(pbis, ppalette->ccond << 1, aicond);
        int fConditionsHold = IsCurrentLevelListed(ppalette->ccond, aicond);
        if (fConditionsHold == 0) {
            if (ppalette->kind != 1)
                SkipBufferedStreamBytes(pbis, cb);
            ppalette->kind = 0;
            return;
        }
    }
    int kind = ppalette->kind;
    if (kind != 1) {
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
                FilterColorRgba8_1ed278(pdwColor);
        }
    }
    ppalette->cqw = (cb + 0xf) >> 4;
}
