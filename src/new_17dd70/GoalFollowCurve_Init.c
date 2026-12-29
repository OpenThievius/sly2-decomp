/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
struct STEPGUARD;
struct GOAL;

void Goal_Init(struct GOAL *pgoal);
void AddGuardSgs(struct STEPGUARD *pguard, int sgs);

void GoalFollowCurve_Init(struct GOALFOLLOWCURVE *pgoal) {
    Goal_Init((struct GOAL *)pgoal);
    pgoal->s = -1.0f;
    AddGuardSgs(pgoal->pstep, 0x2E);
}
