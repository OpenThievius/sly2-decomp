// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "goals.h"
extern "C" void Goal_Init(GOALNOTICE *);
extern "C" void AddGuardSgs(void *, int);
extern "C" void func_00175758(GOALNOTICE *pgoal)
{
    Goal_Init(pgoal);
    AddGuardSgs(pgoal->pstep, 0x1D);
    pgoal->state = -1;
}
