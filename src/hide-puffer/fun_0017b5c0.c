/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

void GoalStand_SetState(struct GOAL *pgoal, s32 state);
void Goal_Activate(struct GOAL *pgoal);

void func_0017B5C0(struct GOAL *pgoal) {
    Goal_Activate(pgoal);
    GoalStand_SetState(pgoal, 0);
}
