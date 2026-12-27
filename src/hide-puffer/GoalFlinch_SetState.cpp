// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "goals.h"
#include "stepguard.h"
#include "sma.h"
extern "C" float GRandInRange(float, float);
extern "C" void SetSmaGoal__FP3SMA3OID(SMA *, int);
extern "C" void GoalFlinch_SetState(GOALFLINCH *pgoal, int state)
{
    if (state == pgoal->stateFlinch)
        return;
    pgoal->stateFlinch = state;
    pgoal->stateF = (float)state;
    switch (state) {
    case 0: {
        if (pgoal->panimref->kind == 1)
            SetSmaGoal__FP3SMA3OID((SMA *)pgoal->panimref->pinst, 0x44);
        float tNow = g_2dded0.t;
        STEPGUARD *pguard = (STEPGUARD *)pgoal->pstep;
        pgoal->tNext = tNow + GRandInRange(pguard->field_0xE7C, pguard->field_0xE80);
        break;
    }
    case 1:
        if (pgoal->panimref->kind == state)
            SetSmaGoal__FP3SMA3OID((SMA *)pgoal->panimref->pinst, 0x43);
        break;
    }
}
