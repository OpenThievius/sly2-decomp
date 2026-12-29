// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGroup[];

extern "C" void *func_00111170(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xF0);
    pobject->pvtbl = g_vtableGroup;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
