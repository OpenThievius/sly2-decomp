/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

struct GOALSTAND;

void Goal_Deactivate(struct GOAL *pgoal);
void GoalStand_SetState(struct GOALSTAND *pgoal, int state);

void func_0017B5F0(struct GOAL *pgoal) {
    Goal_Deactivate(pgoal);
    GoalStand_SetState((struct GOALSTAND *)pgoal, -1);
}
