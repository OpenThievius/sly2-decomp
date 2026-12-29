// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableClonePool[];

extern "C" void *func_00110BB8(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x100);
    pobject->pvtbl = g_vtableClonePool;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
