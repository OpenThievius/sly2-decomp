// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGoalJump[];

extern "C" void *NewGoalJump(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xA0);
    pobject->pvtbl = g_vtableGoalJump;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
