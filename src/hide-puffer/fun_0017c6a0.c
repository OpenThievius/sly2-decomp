/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

void GoalGotoTarget_SetState(struct GOAL *pgoal, s32 state);
void Goal_Activate(struct GOAL *pgoal);

void func_0017C6A0(struct GOAL *pgoal) {
    Goal_Activate(pgoal);
    GoalGotoTarget_SetState(pgoal, 0);
}
