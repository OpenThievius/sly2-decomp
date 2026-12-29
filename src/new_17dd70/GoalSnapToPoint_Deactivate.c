/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

struct STEPGUARD;
struct GOAL;
void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);

void GoalSnapToPoint_Deactivate(struct GOALSNAPTOPOINT *pgoal) {
    Goal_Deactivate(pgoal);
    RemoveGuardSgs(pgoal->pstep, 0x2D);
}
