// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "step.h"
#include "clock.h"
#include "stepguard.h"
#include "goals.h"
#include "crv.h"
#include "goal.h"
extern "C" {
struct GOAL *PushStepGoal(struct STEP *pstep, s32 type);
struct LO;
s128 PosLoWorld(LO *plo);
void MeasureCrv(CRV *);
void GoalFollowCrv_SetCrv(GOALFOLLOWCRV *, CRV *, int);
void GoalFollowRoute_JumpToWaypoint(GOALFOLLOWROUTE *);
}
extern float g_2be7b0;
extern float g_2be7b4;
extern "C" void GoalFollowRoute_SetState(GOALFOLLOWROUTE *pgoal, int newState)
{
    if (newState == pgoal->state)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = newState;
    pgoal->tState = g_2dded0.t;
    switch (newState) {
    case 0:
        switch (pgoal->proute->kind) {
        case 0: {
            GOALFOLLOWCRVANIM *pfollow = (GOALFOLLOWCRVANIM *)PushStepGoal(pgoal->pstep, GOALCID_FollowCrvAnim);
            CRV *pcrv = (CRV *)pgoal->pstep->pcrv;
            QW pos = PosLoWorld(pgoal->pstep);
            QW goal = PosGoalTarget(&pgoal->proute->awaypoint[pgoal->index], pos);
            float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(pos, goal))));
            float dtWalk = distance / g_2be7b0;
            float dtClamped = dtWalk < g_2be7b4 ? g_2be7b4 : dtWalk;
            pgoal->tEnd = g_2dded0.t + dtClamped;
            pcrv->ccv = 2;
            pcrv->apos[0] = pos;
            pcrv->apos[1] = goal;
            MeasureCrv(pcrv);
            pfollow->field_0x40 = 1;
            pfollow->field_0x64 = 10.0f;
            GoalFollowCrv_SetCrv(pfollow, pcrv, 0);
            pfollow->Activate();
            break;
        }
        case 1:
            GoalFollowRoute_JumpToWaypoint(pgoal);
            break;
        }
        break;
    case 1: {
        GOALSNAPTOPOINT *psnap = (GOALSNAPTOPOINT *)PushStepGoal(pgoal->pstep, GOALCID_SnapToPoint);
        psnap->target = pgoal->proute->awaypoint[pgoal->index];
        psnap->Activate();
        break;
    }
    }
}
