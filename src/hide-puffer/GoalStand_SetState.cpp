// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "clock.h"
#include "goal.h"
extern "C" struct GOAL *PushStepGoal(STEP *pstep, s32 type);
extern "C" void GoalStand_SetState(GOALSTAND *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    if (pgoal->state == 0)
        ((STEPGUARD *)pgoal->pstep)->field_0xF60 = 0;
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    if (state == 0) {
        GOALANIM *panim = (GOALANIM *)PushStepGoal(pgoal->pstep, GOALCID_Anim);
        panim->sgs = 0x11;
        panim->ptarget = pgoal->ptarget;
        panim->Activate();
        ((STEPGUARD *)pgoal->pstep)->field_0xF60 = 1;
    }
}
