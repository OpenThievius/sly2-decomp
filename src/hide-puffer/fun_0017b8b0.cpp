// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "clock.h"
extern "C" void Goal_Pop(GOAL **);
extern "C" GOAL *func_00205438(STEPGUARD *, int);
extern "C" void func_00208540(STEPGUARD *, int);
void func_0017B8B0(GOALB2 *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    switch (state) {
    case 0: {
        GOAL *panim = func_00205438((STEPGUARD *)pgoal->pstep, GOALCID_Anim9E);
        panim->Activate();
        func_00208540((STEPGUARD *)pgoal->pstep, 0);
        break;
    }
    case 1: {
        GOALNOTICE *pturn = (GOALNOTICE *)func_00205438((STEPGUARD *)pgoal->pstep, GOALCID_Notice);
        pturn->ptarget = pgoal->ppick;
        pturn->field_0x40 = 1;
        pturn->Activate();
        break;
    }
    case 2: {
        GOALANIM *panim = (GOALANIM *)func_00205438((STEPGUARD *)pgoal->pstep, GOALCID_Anim9E);
        panim->sgs = 1;
        panim->Activate();
        break;
    }
    }
}
