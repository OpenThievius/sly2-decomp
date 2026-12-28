// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" void func_00174920(GOALANIM *);
extern "C" void func_00179F70(GOALANIM *pgoal)
{
    func_00174920(pgoal);
    pgoal->sgs = 0xF;
}
