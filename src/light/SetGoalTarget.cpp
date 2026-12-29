// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
extern "C" void GoalGoto_Replan(GOALGOTO *);
/* Gives the goal a new target and plans to it at once */
extern "C" void SetGoalTarget(GOALGOTO *pgoal, GOALTARGET *ptarget)
{
    pgoal->target = *ptarget;
    pgoal->tReplan = -3.402823466e+38f;
    GoalGoto_Replan(pgoal);
}
