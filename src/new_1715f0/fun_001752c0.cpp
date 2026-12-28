// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goal.h"
extern "C" void GoalAnim_Deactivate(GOAL *);
extern "C" void func_001752C0(GOAL *pgoal)
{
    GoalAnim_Deactivate(pgoal);
    ((STEPGUARD *)pgoal->pstep)->fFlag = 0;
}
