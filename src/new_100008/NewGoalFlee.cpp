// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGoalFlee[];

extern "C" void *NewGoalFlee(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x50);
    pobject->pvtbl = g_vtableGoalFlee;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
