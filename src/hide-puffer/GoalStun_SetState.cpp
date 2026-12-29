// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "clock.h"
#include "bytes8.h"
/* the sgs of the animation goal of each state */
struct SGSTABLE { union { struct { BYTES8 a; BYTES8 b; int c; }; int asgs[5]; }; };
extern "C" const SGSTABLE RO_002A55A0;
extern "C" void Goal_Pop(GOAL **ppgoal);
extern "C" void Goal_MarkInactive(GOAL *goal);
extern "C" struct GOAL *PushStepGoal(STEP *pstep, s32 type);
extern "C" void GoalStun_SetState(GOALB0 *pgoal, int state)
{
    if (pgoal->state == state)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4: {
        GOALANIM *panim = (GOALANIM *)PushStepGoal(pgoal->pstep, GOALCID_Anim);
        SGSTABLE table = RO_002A55A0;
        panim->sgs = table.asgs[pgoal->state];
        panim->Activate();
        ((STEPGUARD *)pgoal->pstep)->fDown = (unsigned)pgoal->state < 2;
        break;
    }
    case -1:
        Goal_MarkInactive(pgoal);
        ((STEPGUARD *)pgoal->pstep)->fDown = 0;
        break;
    }
}
