/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jt.h"

struct LO;

extern "C" {
void StartAttach(void *pvAttach, int kind, LO *ptarget, int imember);
struct CARRYPART;
void Carry_PutDown(CARRYPART *pcarry, LO *target);

void PutDownJtCarry(JT *pjt, LO *ptarget) {
    if (ptarget != 0) {
        StartAttach(pjt->PvAttach(), 5, ptarget, 0);
        Carry_PutDown((CARRYPART *)pjt->PvAttachCarry(), ptarget);
    } else if (pjt->attachKind == 5) {
        pjt->SetMode(0);
    }
}
}
