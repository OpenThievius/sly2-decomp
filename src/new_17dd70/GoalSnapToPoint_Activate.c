/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
struct GOAL;

void GoalSnapToPoint_Snap(struct GOALSNAPTOPOINT *pgoal);
void Goal_Activate(struct GOAL *pgoal);

void GoalSnapToPoint_Activate(struct GOALSNAPTOPOINT *pgoal) {
    Goal_Activate((struct GOAL *)pgoal);
    GoalSnapToPoint_Snap(pgoal);
}
