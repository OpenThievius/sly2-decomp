/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"
struct GOAL;

struct GOALB8;

struct GOAL;
struct GOALB8;
void GoalCrvRun_SetState(struct GOALB8 *pgoal, int state);
void Goal_Activate(struct GOAL *pgoal);

void GoalCrvRun_Activate(struct GOAL *pgoal) {
    Goal_Activate(pgoal);
    GoalCrvRun_SetState((struct GOALB8 *)pgoal, 0);
}
