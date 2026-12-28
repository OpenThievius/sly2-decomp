// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" void Goal_Pop(GOAL **ppgoal);
extern "C" struct GOAL *PushStepGoal(STEP *pstep, s32 type);
extern "C" void GoalFollowCrv_SetCrv(GOALFOLLOWCRV *, CRV *, int);
extern "C" void GoalAlertStand_SetState(GOALB3 *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    switch (state) {
    case 0: {
        GOALANIM *panim = (GOALANIM *)PushStepGoal(pgoal->pstep, GOALCID_Anim9E);
        panim->ptarget = ((STEPGUARD *)pgoal->pstep)->palert->palo;
        panim->Activate();
        break;
    }
    case 1: {
        GOALFOLLOWCRVANIM *pgoalFollow = (GOALFOLLOWCRVANIM *)PushStepGoal(pgoal->pstep, GOALCID_FollowCrvAnim);
        GoalFollowCrv_SetCrv(pgoalFollow, (CRV *)((STEPGUARD *)pgoal->pstep)->pcrv, 0);
        pgoalFollow->kind = 8;
        pgoalFollow->ptarget = ((STEPGUARD *)pgoal->pstep)->palert->palo;
        pgoalFollow->Activate();
        break;
    }
    }
}
