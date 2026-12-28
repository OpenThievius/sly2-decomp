/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"
struct GOAL;

struct GOAL;
struct STEPGUARD;
void AddGuardSgs(struct STEPGUARD *pguard, int sgs);
void GoalGoto_Replan(struct GOALGOTO *goal);
void GoalGoto_SetState(struct GOALGOTO *goal, int newState);
void Goal_Activate(struct GOAL *pgoal);

void GoalGoto_Activate(struct GOALGOTO *pgoal) {
    if (pgoal->field_0x38 != -1) {
        AddGuardSgs(pgoal->pstep, pgoal->field_0x38);
    }
    Goal_Activate((struct GOAL *)pgoal);
    GoalGoto_SetState(pgoal, GOALGOTOSTATE_Wait);
    GoalGoto_Replan(pgoal);
}
