/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

struct GOALANIM;

void GoalAnim_Deactivate(struct GOALANIM *goal);
void Goal_MarkInactive(struct GOAL *pgoal);

void GoalJump_Deactivate(struct GOAL *pgoal) {
    GoalAnim_Deactivate((struct GOALANIM *)pgoal);
    Goal_MarkInactive(pgoal);
}
