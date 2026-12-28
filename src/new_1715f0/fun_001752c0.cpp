// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goal.h"
extern "C" void func_00174B28(GOAL *);
extern "C" void func_001752C0(GOAL *pgoal)
{
    func_00174B28(pgoal);
    ((STEPGUARD *)pgoal->pstep)->fFlag = 0;
}
