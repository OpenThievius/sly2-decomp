// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" void Goal_Init(GOAL *pgoal);
extern "C" void GoalStand_Init(GOALSTAND *pgoal)
{
    Goal_Init(pgoal);
    pgoal->state = -1;
}
