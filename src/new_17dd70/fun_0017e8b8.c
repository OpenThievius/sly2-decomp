/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
struct GOAL;

void GoalSnapToPoint_Snap(struct GOALSNAPTOPOINT *pgoal);
void Goal_Activate(struct GOAL *pgoal);

void func_0017E8B8(struct GOALSNAPTOPOINT *pgoal) {
    Goal_Activate((struct GOAL *)pgoal);
    GoalSnapToPoint_Snap(pgoal);
}
