/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalpost.h"
struct GOAL;

void GoalPostWatch_SetState(struct GOALPOSTWATCH *pgoal, s32 state);
void Goal_Activate(struct GOAL *pgoal);

/* GoalPostWatch_Activate */
void func_00155A38(struct GOALPOSTWATCH *pgoal)
{
    Goal_Activate((struct GOAL *)pgoal);
    GoalPostWatch_SetState(pgoal, 0);
}
