// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" void Goal_Init(GOAL *pgoal);
extern "C" void AddGuardSgs(STEPGUARD *, int);
extern "C" void func_0017B808(GOALB2 *pgoal)
{
    Goal_Init(pgoal);
    AddGuardSgs((STEPGUARD *)pgoal->pstep, 0x20);
    pgoal->state = -1;
}
