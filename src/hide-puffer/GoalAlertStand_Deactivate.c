/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"
struct STEPGUARD;
struct GOAL;

struct GOALB3;

void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void GoalAlertStand_SetState(struct GOALB3 *pgoal, int state);

void GoalAlertStand_Deactivate(struct GOAL *pgoal) {
    Goal_Deactivate(pgoal);
    GoalAlertStand_SetState((struct GOALB3 *)pgoal, -1);
    RemoveGuardSgs(pgoal->pstep, 0x19);
}
