// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "carrythrow.h"
extern "C" {
void FadeAloIn(SO *palo, float dt);
s128 PosLoWorld(LO *plo);
void CarryThrow_UpdateArc(CARRYTHROW *pcarry, int fLimitRate);
void CarryThrow_SetState(CARRYTHROW *pcarry, int state);
}
extern "C" void StartJtCarry(JT *jt, void *palo, void *ploFrom)
{
    FadeAloIn((SO *)palo, 0.25f);
    jt->pgadgetLeased = (GADGETOBJ *)palo;
    jt->posCarryFrom = PosLoWorld((LO *)ploFrom);
    CarryThrow_UpdateArc((CARRYTHROW *)jt->PvCarry(), 0);
    jt->SetMode(7);
    CarryThrow_SetState((CARRYTHROW *)jt->PvCarry(), CARRYTHROWS_Throw);
}
