/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void GoalReact_SetState(struct GOALREACT *pgoal, int state);

void GoalReact_Deactivate(struct GOALREACT *goal) {
    Goal_Deactivate(goal);
    GoalReact_SetState(goal, -1);
    RemoveGuardSgs(GOAL_GUARD(goal), 0x18);
}
