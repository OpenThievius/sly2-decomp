// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
#include "clock.h"
extern "C" void Goal_Pop(GOAL **);
extern "C" GOAL *func_00205438(STEPGUARD *, int);
extern "C" void GoalFollowCrv_SetCrv(GOAL *, void *, int);
extern "C" void GoalGoto_SetState(GOALGOTO *goal, int newState)
{
    int previous = goal->state;
    if (newState == previous)
        return;
    /* Idle and the two curve-following states keep the child goal between them; any other change pops it. */
    if (newState >= GOALGOTOSTATE_Idle && newState < GOALGOTOSTATE_FollowRoute && previous >= GOALGOTOSTATE_Idle && previous < GOALGOTOSTATE_FollowRoute) {
        goal->state = newState;
    } else {
        Goal_Pop(&goal->pgoalChild);
        goal->state = newState;
    }
    goal->tState = g_2dded0.t;
    switch (newState) {
    case GOALGOTOSTATE_None:
    case GOALGOTOSTATE_Idle:
        break;
    case GOALGOTOSTATE_Wait: {
        GOALANIM *hold = (GOALANIM *)func_00205438(GOAL_GUARD(goal), GOALCID_Anim9E);
        hold->ptarget = goal->ptarget;
        hold->Activate();
        break;
    }
    case GOALGOTOSTATE_FollowRoute: {
        GOALFOLLOWROUTE *route = (GOALFOLLOWROUTE *)func_00205438(GOAL_GUARD(goal), 0xBE);
        route->proute = (ROUTE *)goal->apzlink[0];
        route->Activate();
        break;
    }
    case GOALGOTOSTATE_FollowPath:
    case GOALGOTOSTATE_FollowToLink: {
        GOALFOLLOWCRVANIM *follow = (GOALFOLLOWCRVANIM *)goal->pgoalChild;
        if (follow == 0) {
            follow = (GOALFOLLOWCRVANIM *)func_00205438(GOAL_GUARD(goal), GOALCID_FollowCrvAnim);
            follow->ptarget = goal->ptarget;
            follow->field_0x40 = goal->fStraight;
            if (goal->ptarget != 0 && goal->field_0xAC == 0 && (GOAL_GUARD(goal)->grf & 4) != 0)
                follow->kind = 8;
            else
                follow->kind = 9;
            GoalFollowCrv_SetCrv(follow, GOAL_GUARD(goal)->pcrv, 0);
            follow->Activate();
            break;
        }
        GoalFollowCrv_SetCrv(follow, GOAL_GUARD(goal)->pcrv, 0);
        break;
    }
    case GOALGOTOSTATE_Snap: {
        GOALSNAPTOPOINT *snap = (GOALSNAPTOPOINT *)func_00205438(GOAL_GUARD(goal), GOALCID_SnapToPoint);
        snap->target = goal->targetSnap;
        snap->Activate();
        break;
    }
    }
}
