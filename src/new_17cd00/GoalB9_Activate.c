/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalb9.h"
#include "sly2.h"
struct GOAL;

void GoalB9_SetState(struct GOALB9 *pgoal, s32 state);
void Goal_Activate(struct GOAL *pgoal);

void GoalB9_Activate(struct GOALB9 *pgoal) {
    Goal_Activate((struct GOAL *)pgoal);
    GoalB9_SetState(pgoal, 0);
}
