// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "bmp.h"
extern "C" int ReadBufferedStreamBytes(void *, int, void *);
extern "C" void SkipBufferedStreamBytes(void *, int);
extern "C" int func_0013FAD0(int, short *);
extern "C" BMP *PidFindInIdTableA_1ed4e0(int);
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);

extern "C" void LoadBmpFromBrx(void *pbis, BMP *pbmp)
{
    ReadBufferedStreamBytes(pbis, 0x18, pbmp);
    int ccond = pbmp->ccond;
    if (ccond > 0) {
        short aicond[0x80];
        ReadBufferedStreamBytes(pbis, ccond * 2, aicond);
        int fEnabled = func_0013FAD0(pbmp->ccond, aicond);
        if (fEnabled == 0) {
            if (pbmp->bmpk != 1) {
                SkipBufferedStreamBytes(pbis, pbmp->cbPixels);
                pbmp->pvPixels = 0;
            }
            pbmp->bmpk = 0;
            return;
        }
    }
    int cb;
    if (pbmp->bmpk == 1) {
        cb = pbmp->cbPixels;
    } else {
        BMP *pbmpShared = PidFindInIdTableA_1ed4e0(pbmp->oid);
        if (pbmpShared != 0) {
            pbmp->pvPixels = pbmpShared->pvPixels;
            SkipBufferedStreamBytes(pbis, pbmp->cbPixels);
        } else {
            ALLOCREQ request;
            request.cb = pbmp->cbPixels;
            request.cbAlign = 0x10;
            void *pvPixels = PvAllocSwImpl__Fi(&request);
            pbmp->pvPixels = pvPixels;
            ReadBufferedStreamBytes(pbis, pbmp->cbPixels, pvPixels);
        }
        cb = pbmp->cbPixels;
    }
    pbmp->cqw = ((unsigned)cb + 0xF) >> 4;
}
