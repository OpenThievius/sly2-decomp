// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "goals.h"
extern "C" void GoalAnim_Init(GOALANIM *);
extern "C" void func_00174FC8(GOALANIM *pgoal)
{
    GoalAnim_Init(pgoal);
    pgoal->sgs = 2;
}
