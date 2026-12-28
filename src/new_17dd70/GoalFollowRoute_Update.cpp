// SPDX-License-Identifier: GPL-3.0-or-later
#include "phys.h"
#include "clock.h"
#include "step.h"
#include "goals.h"
#include "pathzone.h"
#include "link.h"
extern "C" {
s32 FGoalFollowRouteDone(struct GOALFOLLOWROUTE *pgoal);
int FGoalSnapToPointDone(GOALSNAPTOPOINT *pgoal);
int GoalFollowRoute_FAtWaypoint(GOALFOLLOWROUTE *);
void GoalFollowRoute_NextWaypoint(struct GOALFOLLOWROUTE *pgoal);
void GoalFollowRoute_SetState(GOALFOLLOWROUTE *, int);
s32 FGoalAnimDone(struct GOALANIM *goal);
s32 GoalFollowCrv_FAtEnd(GOALFOLLOWCRV *pgoal);
}
extern "C" void GoalFollowRoute_Update(GOALFOLLOWROUTE *pgoal)
{
    ROUTE *proute;
    PHYS *pphys;
    LINK *plink;
    PATHZONE *pzone;
    Goal_Update(pgoal);
    if (FGoalFollowRouteDone(pgoal))
        return;
    switch (pgoal->state) {
    case 1:
        if (FGoalSnapToPointDone((GOALSNAPTOPOINT *)pgoal->pgoalChild) != 0)
            GoalFollowRoute_NextWaypoint(pgoal);
        break;
    case 0: {
        proute = pgoal->proute;
        switch (proute->kind) {
        case 1:
            if (FGoalAnimDone((GOALANIM *)pgoal->pgoalChild)) {
                if (GoalFollowRoute_FAtWaypoint(pgoal))
                    GoalFollowRoute_NextWaypoint(pgoal);
                else
                    GoalFollowRoute_SetState(pgoal, 1);
            }
            break;
        case 0: {
            if (pgoal->tEnd < g_2dded0.t) {
                GoalFollowRoute_SetState(pgoal, 1);
                return;
            }
            pphys = pgoal->pstep->pphys;
            plink = 0;
            if (pphys)
                plink = pphys->plink;
            pzone = 0;
            if (plink)
                pzone = plink->zone;
            if (pzone == proute->ppathzone) {
                if (GoalFollowCrv_FAtEnd((GOALFOLLOWCRV *)pgoal->pgoalChild))
                    GoalFollowRoute_NextWaypoint(pgoal);
            }
            break;
        }
        }
        break;
    }
    }
}
