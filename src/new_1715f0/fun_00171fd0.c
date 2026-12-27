/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

void Goal_Deactivate(void);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void SetSearchGoal(struct GOALSEARCH *search, struct GOAL *goal);
void SetSearchState(struct GOALSEARCH *goal, int newState);

void func_00171FD0(struct GOALSEARCH *goal) {
    Goal_Deactivate();
    SetSearchState(goal, -1);
    RemoveGuardSgs(GOAL_GUARD(goal), 0x1F);
    SetSearchGoal(goal, 0);
}
