/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

void GoalNotice_SetState(struct GOALNOTICE *goal, s32 state);
void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);

void GoalNotice_Deactivate(struct GOALNOTICE *goal) {
    Goal_Deactivate(goal);
    GoalNotice_SetState(goal, -1);
    RemoveGuardSgs(GOAL_GUARD(goal), 0x1D);
}
