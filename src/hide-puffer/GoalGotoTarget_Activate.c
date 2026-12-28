/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"
struct GOAL;

struct GOALGOTOTARGET;

void GoalGotoTarget_SetState(struct GOALGOTOTARGET *pgoal, int state);
void Goal_Activate(struct GOAL *pgoal);

void GoalGotoTarget_Activate(struct GOAL *pgoal) {
    Goal_Activate(pgoal);
    GoalGotoTarget_SetState((struct GOALGOTOTARGET *)pgoal, 0);
}
