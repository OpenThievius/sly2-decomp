/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"
struct GOAL;

struct GOALB2;

void GoalB2_SetState(struct GOALB2 *pgoal, int state);
void Goal_Activate(struct GOAL *pgoal);

void GoalB2_Activate(struct GOAL *pgoal) {
    Goal_Activate(pgoal);
    GoalB2_SetState((struct GOALB2 *)pgoal, 0);
}
