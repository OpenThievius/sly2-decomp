// SPDX-License-Identifier: GPL-3.0-or-later
#include "bis.h"
#include "alloc.h"
#include "sw.h"
#define EPISODE_RECORD_COUNT 9

struct LEVELLIST { s32 c; s16 *as; };
extern "C" {
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
int ReadBufferedBlock64(void *stream, void *destination);
extern s32 B_003E1C38;
extern s32 B_003E1C3C;
extern LEVELID *B_003E1C40;
extern s32 *B_003E1C44;
extern s32 *B_003E1C48;
extern LEVELLIST *B_003E1C4C;
extern LEVELID *B_003E1C50;
}
static inline void *PvAllocSw(ALLOCREQ *preq, int cb, int cbAlign)
{
    preq->cb = cb;
    preq->cbAlign = cbAlign;
    return PvAllocSwImpl__Fi(preq);
}
extern "C" void LoadLevelTableFromBrx(void *unused, BufferedStream *pbis)
{
    ALLOCREQ req;
    B_003E1C38 = pbis->ReadU32();
    B_003E1C3C = pbis->ReadU32();
    B_003E1C40 = (LEVELID *)PvAllocSw(&req, B_003E1C38 * sizeof(LEVELID), 0x10);
    B_003E1C44 = (s32 *)PvAllocSw(&req, B_003E1C38 * sizeof(s32), 0x10);
    B_003E1C48 = (s32 *)PvAllocSw(&req, B_003E1C38 * sizeof(s32), 0x10);
    B_003E1C4C = (LEVELLIST *)PvAllocSw(&req, B_003E1C38 * sizeof(LEVELLIST), 0x10);
    req.cb = EPISODE_RECORD_COUNT * sizeof(LEVELID);
    req.cbAlign = 0x10;
    B_003E1C50 = (LEVELID *)AllocateZeroedFrontMemory(&req);
    for (int ilevel = 0; ilevel < B_003E1C38; ilevel++) {
        ReadBufferedBlock64(pbis, &B_003E1C40[ilevel]);
        B_003E1C44[ilevel] = pbis->ReadU8();
        B_003E1C48[ilevel] = pbis->ReadU8();
        if (pbis->ReadU8())
            B_003E1C50[B_003E1C44[ilevel]] = B_003E1C40[ilevel];
        LEVELLIST *plist = &B_003E1C4C[ilevel];
        plist->c = pbis->ReadU8();
        plist->as = (s16 *)PvAllocSw(&req, plist->c * sizeof(s16), 0x10);
        for (int ientry = 0; ientry < plist->c; ientry++)
            plist->as[ientry] = pbis->ReadU16();
    }
}
