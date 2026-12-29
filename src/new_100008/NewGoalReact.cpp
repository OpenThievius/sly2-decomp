// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGoalReact[];

extern "C" void *NewGoalReact(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x50);
    pobject->pvtbl = g_vtableGoalReact;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
