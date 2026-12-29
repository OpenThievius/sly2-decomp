/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
struct GOAL;

void Goal_Init(struct GOAL *pgoal);
void AddGuardSgs(struct STEPGUARD *pguard, int sgs);

void GoalSnapToPoint_Init(struct GOALSNAPTOPOINT *pgoal) {
    Goal_Init((struct GOAL *)pgoal);
    AddGuardSgs(pgoal->pstep, 0x2D);
}
