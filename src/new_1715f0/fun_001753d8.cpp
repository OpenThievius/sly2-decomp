// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "goals.h"
extern "C" void func_001EEF68(GOALREACT *);
extern "C" void AddGuardSgs(void *, int);
extern "C" void func_001753D8(GOALREACT *pgoal)
{
    func_001EEF68(pgoal);
    AddGuardSgs(pgoal->pstep, 0x18);
    pgoal->state = -1;
}
