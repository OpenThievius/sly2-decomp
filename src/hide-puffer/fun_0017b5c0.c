/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"
struct GOAL;

struct GOALSTAND;

void GoalStand_SetState(struct GOALSTAND *pgoal, int state);
void Goal_Activate(struct GOAL *pgoal);

void func_0017B5C0(struct GOAL *pgoal) {
    Goal_Activate(pgoal);
    GoalStand_SetState((struct GOALSTAND *)pgoal, 0);
}
