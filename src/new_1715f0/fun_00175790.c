/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
struct GOAL;

void GoalNotice_SetState(struct GOALNOTICE *goal, s32 state);
void Goal_Activate(struct GOAL *pgoal);
void SetGuardAlertObject(struct STEPGUARD *pguard, struct LO *ptarget);

void func_00175790(struct GOALNOTICE *goal) {
    Goal_Activate((struct GOAL *)goal);
    GoalNotice_SetState(goal, 3);
    SetGuardAlertObject(GOAL_GUARD(goal), goal->ptarget);
}
