/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

void Goal_Deactivate(struct GOAL *pgoal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);

void GoalGotoTarget_Deactivate(struct GOAL *pgoal) {
    Goal_Deactivate(pgoal);
    RemoveGuardSgs(pgoal->pstep, 0x26);
}
