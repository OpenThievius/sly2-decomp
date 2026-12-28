/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

struct GOALB2;

void Goal_Deactivate(struct GOAL *pgoal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void GoalB2_SetState(struct GOALB2 *pgoal, int state);

void GoalB2_Deactivate(struct GOAL *pgoal) {
    Goal_Deactivate(pgoal);
    GoalB2_SetState((struct GOALB2 *)pgoal, -1);
    RemoveGuardSgs(pgoal->pstep, 0x20);
}
