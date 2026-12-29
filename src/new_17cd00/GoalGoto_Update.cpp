// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goal.h"
#include "pathzone.h"
#include "sw.h"
#include "goals.h"
#include "clock.h"
extern "C" SW g_sw;
extern "C" float D_FLT_002BE75C;
extern "C" float D_FLT_002BE758;
extern "C" s32 Goal_FHasActiveLinked(GOAL *goal);
extern "C" int GoalFollowCrv_FAtEnd(GOALFOLLOWCRV *);
extern "C" void GoalGoto_SetState(GOALGOTO *, int);
extern "C" int func_001792E8(GOALFOLLOWCRVANIM *);
struct CRV;
extern "C" f32 SMaxCrv(struct CRV *crv);
extern "C" void GetPathPosFromS(struct CRV *pcrv, QW *ppos, QW *pnormTangent, f32 s);
extern "C" s32 FGoalFollowRouteDone(struct GOALFOLLOWROUTE *pgoal);
extern "C" int FGoalSnapToPointDone(GOALSNAPTOPOINT *pgoal);
extern "C" void GoalGoto_Replan(GOALGOTO *);
extern "C" void GoalGoto_Update(GOALGOTO *goal)
{
    int previous;
    Goal_Update(goal);
    if ((GOAL_GUARD(goal)->grf & 2) == 0)
        return;
    while (!Goal_FHasActiveLinked(goal)) {
        previous = goal->state;
        switch (previous) {
        case GOALGOTOSTATE_FollowPath:
        case GOALGOTOSTATE_FollowToLink: {
            GOALFOLLOWCRVANIM *follow = (GOALFOLLOWCRVANIM *)goal->pgoalChild;
            if (previous == GOALGOTOSTATE_FollowToLink && GoalFollowCrv_FAtEnd(follow)) {
                GoalGoto_SetState(goal, GOALGOTOSTATE_FollowRoute);
            } else if (g_2dded0.t - goal->tReplan > D_FLT_002BE758 || goal->stampPzgraph != g_sw.ppzgraph->stamp) {
                GoalGoto_Replan(goal);
            } else if (func_001792E8(follow)) {
                float ahead = follow->s + D_FLT_002BE75C;
                float max = SMaxCrv(follow->pcrv);
                goal->targetSnap.pcrv = 0;
                goal->targetSnap.plo = 0;
                GetPathPosFromS(follow->pcrv, &goal->targetSnap.pos, 0, ahead < max ? ahead : max);
                ((VECTOR *)&goal->targetSnap.pos)->z = ((VECTOR *)goal->pstep->ppos)->z;
                GoalGoto_SetState(goal, GOALGOTOSTATE_Snap);
            }
            break;
        }
        case GOALGOTOSTATE_FollowRoute:
            if (FGoalFollowRouteDone((GOALFOLLOWROUTE *)goal->pgoalChild))
                GoalGoto_Replan(goal);
            break;
        case GOALGOTOSTATE_Snap:
            if (FGoalSnapToPointDone((GOALSNAPTOPOINT *)goal->pgoalChild))
                GoalGoto_Replan(goal);
            break;
        }
        if (previous == goal->state)
            break;
    }
}
