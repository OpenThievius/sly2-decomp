// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"
#include "so.h"
#include "xf.h"
#include "crv.h"

#define CHASER_STATES 5

extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
CRV *PcrvNew(s32 oid, s32 ccv);
struct SOHIT;
void SoHit_PostLoad(SOHIT *psohit);
struct LO;
void ResolveAnimEntryOids(struct LO *ploContext, s32 centry, struct ANIMENTRY *aentry);

void Chaser_PostLoad(CHASER *pchaser) {
    SoHit_PostLoad(pchaser);
    pchaser->pcrv = PcrvNew(0x2C9, 0x10);
    if (pchaser->pxfLinear != 0) {
        SetXfKind(pchaser, pchaser->pxfLinear, 2);
    }
    if (pchaser->pxfAngular != 0) {
        SetXfKind(pchaser, pchaser->pxfAngular, 2);
    }
    ResolveAnimEntryOids(pchaser, CHASER_STATES, pchaser->aentry);
}

}
