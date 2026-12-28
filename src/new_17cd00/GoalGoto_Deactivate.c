/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

void GoalGoto_SetState(struct GOALGOTO *goal, int newState);
void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);

void GoalGoto_Deactivate(struct GOALGOTO *pgoal) {
    Goal_Deactivate(pgoal);
    GoalGoto_SetState(pgoal, GOALGOTOSTATE_None);
    if (pgoal->field_0x38 != -1) {
        RemoveGuardSgs(pgoal->pstep, pgoal->field_0x38);
    }
}
