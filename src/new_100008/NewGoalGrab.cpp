// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002D03A0[];

extern "C" void *NewGoalGrab(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x70);
    pobject->pvtbl = D_002D03A0;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
