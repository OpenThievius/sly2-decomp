// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGoalMurrayAi[];

extern "C" void *func_001139D8(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x40);
    pobject->pvtbl = g_vtableGoalMurrayAi;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
