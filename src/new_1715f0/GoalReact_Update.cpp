// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goals.h"
extern "C" s32 Goal_FHasActiveLinked(GOAL *goal);
extern "C" s32 FGoalAnimDone(struct GOALANIM *goal);
extern "C" void GoalReact_SetState(GOALREACT *, int);
extern "C" void GoalReact_Update(GOALREACT *pgoal)
{
    Goal_Update(pgoal);
    for (;;) {
        if (Goal_FHasActiveLinked(pgoal) != 0)
            return;
        int state = pgoal->state;
        switch (state) {
        case 0:
            if (pgoal->fHit != 0)
                GoalReact_SetState(pgoal, 1);
            else if (FGoalAnimDone((GOALANIM *)pgoal->pgoalChild) != 0)
                GoalReact_SetState(pgoal, -1);
            break;
        case 1:
            if (FGoalAnimDone((GOALANIM *)pgoal->pgoalChild) != 0)
                GoalReact_SetState(pgoal, -1);
            break;
        }
        if (state == pgoal->state)
            break;
    }
}
