// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "stepguard.h"
#include "goals.h"
#include "goal.h"
extern "C" {
struct GOAL *PushStepGoal(struct STEP *pstep, s32 type);
void GoalFlee_PickFleePoint(GOALFLEE *);
}
extern "C" void GoalFlee_SetState(GOALFLEE *pgoal, int newState)
{
    if (newState == pgoal->state)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = newState;
    pgoal->tState = g_2dded0.t;
    switch (newState) {
    case 0: {
        GOALANIM *pidle = (GOALANIM *)PushStepGoal(pgoal->pstep, GOALCID_Anim);
        pidle->sgs = 0xB;
        pidle->ptarget = pgoal->ptarget;
        pidle->Activate();
        break;
    }
    case 1: {
        GOALGOTO *pgoto = (GOALGOTO *)PushStepGoal(pgoal->pstep, GOALCID_Goto);
        pgoto->fLink = 1;
        pgoto->field_0x38 = 0x1C;
        GoalFlee_PickFleePoint(pgoal);
        pgoto->Activate();
        break;
    }
    case 2: {
        GOALANIM *palert = (GOALANIM *)PushStepGoal(pgoal->pstep, GOALCID_Anim9E);
        palert->sgs = 1;
        palert->Activate();
        break;
    }
    }
}
