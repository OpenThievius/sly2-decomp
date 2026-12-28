/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
struct GOALNOTICE;
struct GOAL;

void GoalNotice_SetState(struct GOALNOTICE *goal, unsigned state);
void Goal_Activate(struct GOAL *pgoal);
void SetGuardAlertObject(struct STEPGUARD *pguard, struct LO *ptarget);

void GoalNotice_Activate(struct GOALNOTICE *goal) {
    Goal_Activate((struct GOAL *)goal);
    GoalNotice_SetState(goal, 3);
    SetGuardAlertObject(GOAL_GUARD(goal), goal->ptarget);
}
