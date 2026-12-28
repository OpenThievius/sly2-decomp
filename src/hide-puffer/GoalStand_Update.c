/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"
struct GOAL;
struct GOALSTAND;

s32 FGoalAnimDone(struct GOALANIM *goal);
void GoalStand_SetState(struct GOALSTAND *pgoal, int state);
void Goal_Update(struct GOAL *pgoal);
s32 Goal_FHasActiveLinked(struct GOAL *goal);

void GoalStand_Update(struct GOALSTAND *pgoal) {
    s32 statePrevious;

    Goal_Update((struct GOAL *)pgoal);
loop_1:
    if (Goal_FHasActiveLinked((struct GOAL *)pgoal) == 0) {
        statePrevious = pgoal->state;
        if ((statePrevious == 0) && (FGoalAnimDone((struct GOALANIM *)pgoal->pgoalChild) != 0)) {
            GoalStand_SetState(pgoal, -1);
        }
        if (statePrevious != pgoal->state) {
            goto loop_1;
        }
    }
}
