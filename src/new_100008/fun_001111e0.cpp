// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableExpls[];

extern "C" void *func_001111E0(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x110);
    pobject->pvtbl = g_vtableExpls;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
