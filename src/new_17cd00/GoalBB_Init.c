/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

void AddGuardSgs(struct STEPGUARD *pguard, int sgs);
void Goal_Init(struct GOAL *goal);

void GoalBB_Init(struct GOAL *pgoal) {
    Goal_Init(pgoal);
    AddGuardSgs(pgoal->pstep, 0x28);
}
