/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalb9.h"
#include "sly2.h"
struct GOAL;

struct GOAL;
struct STEPGUARD;
void AddGuardSgs(struct STEPGUARD *pguard, int sgs);
void Goal_Init(struct GOAL *pgoal);

void GoalB9_Init(struct GOALB9 *pgoal) {
    Goal_Init((struct GOAL *)pgoal);
    pgoal->state = -1;
    AddGuardSgs(pgoal->pstep, 0x27);
}
