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
void func_0017F138(SOHIT *psohit);
struct LO;
void func_0017F408(struct LO *ploContext, s32 centry, struct ANIMENTRY *aentry);

void Chaser_PostLoad(CHASER *pchaser) {
    func_0017F138(pchaser);
    pchaser->pcrv = PcrvNew(0x2C9, 0x10);
    if (pchaser->pxfLinear != 0) {
        SetXfKind(pchaser, pchaser->pxfLinear, 2);
    }
    if (pchaser->pxfAngular != 0) {
        SetXfKind(pchaser, pchaser->pxfAngular, 2);
    }
    func_0017F408(pchaser, CHASER_STATES, pchaser->aentry);
}

}
