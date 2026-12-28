/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

void GoalReact_SetState(struct GOALREACT *goal, s32 state);
void Goal_Activate(void);
void Goal_MarkActive(struct GOALREACT *goal);

void func_00175410(struct GOALREACT *goal) {
    Goal_Activate();
    GoalReact_SetState(goal, 0);
    Goal_MarkActive(goal);
}
