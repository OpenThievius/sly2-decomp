// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goal.h"
#include "goals.h"
extern "C" {
int func_00209098(STEPGUARD *pguard);
void GoalB2_PickTarget(GOALB2 *);
void GoalB2_SetState(GOALB2 *, int);
s32 Goal_FHasActiveLinked(GOAL *goal);
s32 FGoalNoticeDone(struct GOALNOTICE *goal);
}
extern "C" void GoalB2_Update(GOALB2 *pgoal)
{
    Goal_Update(pgoal);
    int fCan = func_00209098((STEPGUARD *)pgoal->pstep);
    GoalB2_PickTarget(pgoal);
    while (Goal_FHasActiveLinked(pgoal) == 0) {
        int previousState = pgoal->state;
        switch (previousState) {
        case 0:
            if (fCan != 0)
                GoalB2_SetState(pgoal, 2);
            else if (pgoal->ppick != 0)
                GoalB2_SetState(pgoal, 1);
            break;
        case 1:
            if (fCan != 0)
                GoalB2_SetState(pgoal, 2);
            else if (pgoal->ppick != 0) {
                if (pgoal->ppick != ((GOALNOTICE *)pgoal->pgoalChild)->ptarget) {
                    GoalB2_SetState(pgoal, -1);
                    GoalB2_SetState(pgoal, 1);
                } else if (FGoalNoticeDone((GOALNOTICE *)pgoal->pgoalChild) != 0)
                    GoalB2_SetState(pgoal, 0);
            } else
                GoalB2_SetState(pgoal, 0);
            break;
        case 2:
            if (fCan == 0)
                GoalB2_SetState(pgoal, 0);
            break;
        }
        if (previousState == pgoal->state)
            break;
    }
}
