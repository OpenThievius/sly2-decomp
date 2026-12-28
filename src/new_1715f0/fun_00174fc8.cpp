// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "goals.h"
extern "C" void func_00174920(GOALANIM *);
extern "C" void func_00174FC8(GOALANIM *pgoal)
{
    func_00174920(pgoal);
    pgoal->sgs = 2;
}
