/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

void GoalSnapToPoint_Snap(struct GOALSNAPTOPOINT *pgoal);
void Goal_Activate(struct GOALSNAPTOPOINT *pgoal);

void func_0017E8B8(struct GOALSNAPTOPOINT *pgoal) {
    Goal_Activate(pgoal);
    GoalSnapToPoint_Snap(pgoal);
}
