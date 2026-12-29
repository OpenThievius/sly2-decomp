// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
extern "C" void Goal_Init(GOAL *pgoal);
extern "C" void AddGuardSgs(STEPGUARD *, int);
extern "C" void GoalFlee_Init(GOALFLEE *pgoal)
{
    Goal_Init(pgoal);
    AddGuardSgs((STEPGUARD *)pgoal->pstep, 0x2B);
    pgoal->state = -1;
}
