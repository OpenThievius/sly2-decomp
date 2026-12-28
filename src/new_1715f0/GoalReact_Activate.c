/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
struct GOAL;

struct GOAL;
void GoalReact_SetState(struct GOALREACT *goal, s32 state);
void Goal_Activate(struct GOAL *pgoal);
void Goal_MarkActive(struct GOALREACT *goal);

void GoalReact_Activate(struct GOALREACT *goal) {
    Goal_Activate((struct GOAL *)goal);
    GoalReact_SetState(goal, 0);
    Goal_MarkActive(goal);
}
