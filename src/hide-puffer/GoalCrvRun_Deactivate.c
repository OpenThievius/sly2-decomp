/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"

struct GOALB8;

struct GOALB8;
struct STEPGUARD;
struct GOAL;
void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void GoalCrvRun_SetState(struct GOALB8 *pgoal, int state);

void GoalCrvRun_Deactivate(struct GOAL *pgoal) {
    Goal_Deactivate(pgoal);
    GoalCrvRun_SetState((struct GOALB8 *)pgoal, -1);
    RemoveGuardSgs(pgoal->pstep, 0x1B);
}
