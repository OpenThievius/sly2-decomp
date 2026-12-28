// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
#include "clock.h"
#include "goal.h"
extern "C" struct GOAL *PushStepGoal(struct STEP *pstep, s32 type);
extern "C" void GoalCrvRun_SetState(GOALB8 *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    if (state != 0) {
        if (state == 1) {
            GOALANIM *panim = (GOALANIM *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_Anim);
            panim->sgs = 2;
            panim->Activate();
        }
    } else {
        GOALANIM *panim = (GOALANIM *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_Anim);
        panim->sgs = 9;
        panim->Activate();
    }
}
