// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" void Goal_Init(GOAL *pgoal);
extern "C" void func_0017B590(GOALSTAND *pgoal)
{
    Goal_Init(pgoal);
    pgoal->state = -1;
}
