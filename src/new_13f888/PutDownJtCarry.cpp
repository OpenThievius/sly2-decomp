/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jt.h"

struct LO;

extern "C" {
void StartAttach(struct ATTACH *pattach, unsigned kind, LO *ptarget, s32 imember);
struct CARRYPART;
void Carry_PutDown(CARRYPART *pcarry, LO *target);

void PutDownJtCarry(JT *pjt, LO *ptarget) {
    if (ptarget != 0) {
        StartAttach((struct ATTACH *)pjt->PvAttach(), 5, ptarget, 0);
        Carry_PutDown((CARRYPART *)pjt->PvAttachCarry(), ptarget);
    } else if (pjt->attachKind == 5) {
        pjt->SetMode(0);
    }
}
}
