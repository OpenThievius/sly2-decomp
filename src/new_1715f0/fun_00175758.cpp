// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "goals.h"
extern "C" void func_001EEF68(GOALNOTICE *);
extern "C" void AddGuardSgs(void *, int);
extern "C" void func_00175758(GOALNOTICE *pgoal)
{
    func_001EEF68(pgoal);
    AddGuardSgs(pgoal->pstep, 0x1D);
    pgoal->state = -1;
}
