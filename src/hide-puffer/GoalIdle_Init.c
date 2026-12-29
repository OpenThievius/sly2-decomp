/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"
struct GOAL;

struct STEPGUARD;

void AddGuardSgs(struct STEPGUARD *pguard, int sgs);
void Goal_Init(struct GOAL *pgoal);

void GoalIdle_Init(struct GOALIDLE *pgoal) {
    Goal_Init((struct GOAL *)pgoal);
    pgoal->state = -1;
    pgoal->tWaitLimit = 3.4028235e38f;
    pgoal->tScriptLimit = 3.4028235e38f;
    AddGuardSgs(pgoal->pstep, 0x1E);
}
