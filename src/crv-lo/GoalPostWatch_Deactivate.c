/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalpost.h"

struct GOAL;

void Goal_Deactivate(struct GOAL *goal);
void RemoveGuardSgs(struct STEPGUARD *guard, s32 sgs);
void GoalPostWatch_SetState(struct GOALPOSTWATCH *pgoal, s32 state);

/* GoalPostWatch_Deactivate */
void GoalPostWatch_Deactivate(struct GOALPOSTWATCH *pgoal)
{
    Goal_Deactivate((struct GOAL *)pgoal);
    GoalPostWatch_SetState(pgoal, -1);
    RemoveGuardSgs(pgoal->pstep, 0x23);
}
