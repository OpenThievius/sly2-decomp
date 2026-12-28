/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "stepguard.h"
#include "goal.h"
#include "goals.h"
extern "C" int FGoalAnimDone(void *);
extern "C" void GoalSnapToPoint_Snap(GOALSNAPTOPOINT *);
extern "C" void func_0017E918(GOALSNAPTOPOINT *pgoal)
{
    Goal_Update(pgoal);
    STEPGUARD *pguard = GOAL_GUARD(pgoal);
    if ((pguard->grf & 1) != 0) {
        if (FGoalAnimDone(pgoal->pgoalChild) != 0) {
            if (func_001C1FA0(&pgoal->target, GOAL_GUARD(pgoal), 25.0f) == 0)
                GoalSnapToPoint_Snap(pgoal);
        }
    } else {
        if (func_001C1FA0(&pgoal->target, pguard, 25.0f) == 0)
            GoalSnapToPoint_Snap(pgoal);
    }
}
