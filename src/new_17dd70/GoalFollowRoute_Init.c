/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
struct GOAL;

void Goal_Init(struct GOAL *pgoal);
void AddGuardSgs(struct STEPGUARD *pguard, int sgs);

void GoalFollowRoute_Init(struct GOALFOLLOWROUTE *pgoal) {
    Goal_Init((struct GOAL *)pgoal);
    pgoal->state = -1;
    AddGuardSgs(pgoal->pstep, 0x2C);
}
