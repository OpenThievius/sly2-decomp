// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "clock.h"
extern "C" float g_2be694;
extern "C" void GoalFollowCrv_SetState(struct GOALFOLLOWCRV *goal, s32 state);
extern "C" void Goal_Pop(GOAL **);
extern "C" GOAL *func_00205438(STEPGUARD *, int);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void GoalFollowCrvAnim_SetState(GOALFOLLOWCRVANIM *pgoal, int state)
{
    unsigned stateOld = pgoal->state;
    if (state == stateOld)
        return;
    GoalFollowCrv_SetState(pgoal, state);
    switch (pgoal->state) {
    case 0:
    case 1:
        if (stateOld > 1) {
            Goal_Pop(&pgoal->pgoalChild);
            GOALANIM *pidle = (GOALANIM *)func_00205438((STEPGUARD *)pgoal->pstep, GOALCID_Anim);
            pidle->sgs = pgoal->kind;
            if (pgoal->kind == 8)
                pidle->ptarget = pgoal->ptarget;
            pidle->Activate();
            pgoal->posLast = PosLoWorld(pgoal->pstep);
            pgoal->tStuck = g_2be694;
        }
        break;
    case 2:
    case 3:
    case 4:
        if (stateOld != 2 && stateOld != 4 && stateOld != 3) {
            Goal_Pop(&pgoal->pgoalChild);
            GOALANIM *palert = (GOALANIM *)func_00205438((STEPGUARD *)pgoal->pstep, GOALCID_Anim9E);
            palert->ptarget = pgoal->ptarget;
            palert->Activate();
        }
        break;
    }
}
