/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

void GoalAnim_SetState(struct GOALANIM *goal, s32 state);
void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);

void GoalAnim_Deactivate(struct GOALANIM *goal) {
    Goal_Deactivate(goal);
    GoalAnim_SetState(goal, 1);
    RemoveGuardSgs(GOAL_GUARD(goal), goal->sgs);
}
