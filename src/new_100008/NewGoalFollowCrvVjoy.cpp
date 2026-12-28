// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002CC4C0[];

extern "C" void *NewGoalFollowCrvVjoy(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xE0);
    pobject->pvtbl = D_002CC4C0;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
