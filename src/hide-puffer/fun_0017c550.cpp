// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" void Goal_Pop(GOAL **ppgoal);
extern "C" GOAL *func_00205438(STEPGUARD *, int);
extern "C" void GoalFollowCrv_SetCrv(GOALFOLLOWCRV *, CRV *, int);
void func_0017C550(GOALB3 *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    switch (state) {
    case 0: {
        GOALANIM *panim = (GOALANIM *)func_00205438((STEPGUARD *)pgoal->pstep, GOALCID_Anim9E);
        panim->ptarget = ((STEPGUARD *)pgoal->pstep)->palert->palo;
        panim->Activate();
        break;
    }
    case 1: {
        GOALFOLLOWCRVANIM *pgoalFollow = (GOALFOLLOWCRVANIM *)func_00205438((STEPGUARD *)pgoal->pstep, GOALCID_FollowCrvAnim);
        GoalFollowCrv_SetCrv(pgoalFollow, (CRV *)((STEPGUARD *)pgoal->pstep)->pcrv, 0);
        pgoalFollow->kind = 8;
        pgoalFollow->ptarget = ((STEPGUARD *)pgoal->pstep)->palert->palo;
        pgoalFollow->Activate();
        break;
    }
    }
}
