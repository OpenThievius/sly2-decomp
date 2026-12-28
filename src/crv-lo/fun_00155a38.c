/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalpost.h"

void GoalPostWatch_SetState(struct GOALPOSTWATCH *pgoal, s32 state);
void Goal_Activate(struct GOALPOSTWATCH *pgoal);

/* GoalPostWatch_Activate */
void func_00155A38(struct GOALPOSTWATCH *pgoal)
{
    Goal_Activate(pgoal);
    GoalPostWatch_SetState(pgoal, 0);
}
