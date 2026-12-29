// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "step.h"
#include "types.h"
#include "goals.h"
extern "C" void Goal_Init(GOAL *pgoal);
extern "C" void AddGuardSgs(STEPGUARD *pguard, int sgs);
extern "C" void GoalReact_Init(GOALREACT *pgoal)
{
    Goal_Init(pgoal);
    AddGuardSgs((STEPGUARD *)pgoal->pstep, 0x18);
    pgoal->state = -1;
}
