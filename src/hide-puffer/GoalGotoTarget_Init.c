/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"
struct GOAL;

struct STEPGUARD;

void AddGuardSgs(struct STEPGUARD *pguard, int sgs);
void Goal_Init(struct GOAL *pgoal);

void GoalGotoTarget_Init(struct GOALGOTOTARGET *pgoal) {
    Goal_Init((struct GOAL *)pgoal);
    pgoal->state = -1;
    AddGuardSgs(pgoal->pstep, 0x26);
}
