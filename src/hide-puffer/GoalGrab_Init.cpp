// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" void func_00174920(GOALANIM *);
extern "C" void GoalGrab_Init(GOALGRAB *pgoal)
{
    func_00174920(pgoal);
    pgoal->sgs = 0x17;
    pgoal->phase = -1;
}
