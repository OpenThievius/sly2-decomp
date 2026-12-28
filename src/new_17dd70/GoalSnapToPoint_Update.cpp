/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "stepguard.h"
#include "goal.h"
#include "goals.h"
extern "C" s32 FGoalAnimDone(struct GOALANIM *goal);
extern "C" void GoalSnapToPoint_Snap(GOALSNAPTOPOINT *);
extern "C" void GoalSnapToPoint_Update(GOALSNAPTOPOINT *pgoal)
{
    Goal_Update(pgoal);
    STEPGUARD *pguard = GOAL_GUARD(pgoal);
    if ((pguard->grf & 1) != 0) {
        if (FGoalAnimDone((GOALANIM *)pgoal->pgoalChild) != 0) {
            if (FGoalTargetInRange(&pgoal->target, GOAL_GUARD(pgoal), 25.0f) == 0)
                GoalSnapToPoint_Snap(pgoal);
        }
    } else {
        if (FGoalTargetInRange(&pgoal->target, pguard, 25.0f) == 0)
            GoalSnapToPoint_Snap(pgoal);
    }
}
