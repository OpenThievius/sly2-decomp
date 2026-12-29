// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" void Goal_Init(GOAL *pgoal);
extern "C" void AddGuardSgs(STEPGUARD *, int);
extern "C" void GoalAlertStand_Init(GOALB3 *pgoal)
{
    Goal_Init(pgoal);
    AddGuardSgs((STEPGUARD *)pgoal->pstep, 0x19);
    pgoal->state = -1;
}
