/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

struct GOALB0;

void Goal_Deactivate(struct GOAL *pgoal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void GoalStun_SetState(struct GOALB0 *pgoal, int state);

void GoalStun_Deactivate(struct GOAL *pgoal) {
    Goal_Deactivate(pgoal);
    GoalStun_SetState((struct GOALB0 *)pgoal, -1);
    RemoveGuardSgs(pgoal->pstep, 0x16);
}
