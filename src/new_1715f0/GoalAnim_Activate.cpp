// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
void AddGuardSgs(STEPGUARD *pguard, s32 sgs);
void GoalAnim_SetState(GOALANIM *goal, s32 state);
GUARDANIM *PguardanimCurrent(STEPGUARD *pguard);
void Goal_Activate(GOAL *pgoal);

void GoalAnim_Activate(GOALANIM *goal) {
    Goal_Activate(goal);
    AddGuardSgs(GOAL_GUARD(goal), goal->sgs);
    if (goal->panimref == 0) {
        goal->panimref = &PguardanimCurrent(GOAL_GUARD(goal))->ref;
        if (goal->panimref == 0) {
            GoalAnim_SetState(goal, 1);
            return;
        }
    }
    GoalAnim_SetState(goal, 0);
}

}
