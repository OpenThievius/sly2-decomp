// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "clock.h"
#include "goal.h"
extern "C" struct GOAL *PushStepGoal(STEP *pstep, s32 type);
extern "C" void SetGuardAlertObject(STEPGUARD *pguard, struct BASIC *pbasicAlert);
extern "C" void GoalB2_SetState(GOALB2 *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    switch (state) {
    case 0: {
        GOAL *panim = PushStepGoal(pgoal->pstep, GOALCID_Anim9E);
        panim->Activate();
        SetGuardAlertObject((STEPGUARD *)pgoal->pstep, 0);
        break;
    }
    case 1: {
        GOALNOTICE *pturn = (GOALNOTICE *)PushStepGoal(pgoal->pstep, GOALCID_Notice);
        pturn->ptarget = pgoal->ppick;
        pturn->field_0x40 = 1;
        pturn->Activate();
        break;
    }
    case 2: {
        GOALANIM *panim = (GOALANIM *)PushStepGoal(pgoal->pstep, GOALCID_Anim9E);
        panim->sgs = 1;
        panim->Activate();
        break;
    }
    }
}
