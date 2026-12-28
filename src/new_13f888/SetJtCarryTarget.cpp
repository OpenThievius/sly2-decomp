// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"

struct LO;

extern "C" {
struct CARRYPART;
struct SO;
void Carry_Attach(CARRYPART *pcarry, SO *so);
void Carry_Detach(CARRYPART *pcarry);
void SetJtAttach5(JT *pjt, LO *ptarget);

void SetJtCarryTarget(JT *pjt, LO *ptarget) {
    SetJtAttach5(pjt, 0);
    if (ptarget != 0) {
        Carry_Attach((CARRYPART *)pjt->PvAttachCarry(), (SO *)ptarget);
        return;
    }
    Carry_Detach((CARRYPART *)pjt->PvAttachCarry());
}

}
