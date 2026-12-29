/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

struct GOAL;
struct STEPGUARD;
void AddGuardSgs(struct STEPGUARD *pguard, int sgs);
void Goal_Init(struct GOAL *pgoal);

void GoalBB_Init(struct GOAL *pgoal) {
    Goal_Init(pgoal);
    AddGuardSgs(pgoal->pstep, 0x28);
}
