// SPDX-License-Identifier: GPL-3.0-or-later
#include "phys.h"
#include "clock.h"
#include "step.h"
#include "goals.h"
#include "pathzone.h"
#include "link.h"
extern "C" {
s32 func_0017E570(struct GOALFOLLOWROUTE *pgoal);
int func_0017EAE8(GOALSNAPTOPOINT *pgoal);
int func_0017E5F0(GOALFOLLOWROUTE *);
void func_0017E580(struct GOALFOLLOWROUTE *pgoal);
void GoalFollowRoute_SetState(GOALFOLLOWROUTE *, int);
s32 FGoalAnimDone(struct GOALANIM *goal);
s32 GoalFollowCrv_FAtEnd(GOALFOLLOWCRV *pgoal);
}
extern "C" void func_0017E458(GOALFOLLOWROUTE *pgoal)
{
    ROUTE *proute;
    PHYS *pphys;
    LINK *plink;
    PATHZONE *pzone;
    Goal_Update(pgoal);
    if (func_0017E570(pgoal))
        return;
    switch (pgoal->state) {
    case 1:
        if (func_0017EAE8((GOALSNAPTOPOINT *)pgoal->pgoalChild) != 0)
            func_0017E580(pgoal);
        break;
    case 0: {
        proute = pgoal->proute;
        switch (proute->kind) {
        case 1:
            if (FGoalAnimDone((GOALANIM *)pgoal->pgoalChild)) {
                if (func_0017E5F0(pgoal))
                    func_0017E580(pgoal);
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
                    func_0017E580(pgoal);
            }
            break;
        }
        }
        break;
    }
    }
}
