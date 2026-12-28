/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalb9.h"
#include "sly2.h"
struct GOALB9;
struct STEPGUARD;
struct GOAL;

void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void GoalB9_SetState(struct GOALB9 *pgoal, int state);

void GoalB9_Deactivate(struct GOALB9 *pgoal) {
    Goal_Deactivate(pgoal);
    GoalB9_SetState(pgoal, -1);
    RemoveGuardSgs(pgoal->pstep, 0x27);
}
