// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGoalNotice[];

extern "C" void *NewGoalNotice(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x60);
    pobject->pvtbl = g_vtableGoalNotice;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
