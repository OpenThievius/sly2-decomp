// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableAccmiss[];

extern "C" void *func_001114A8(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x140);
    pobject->pvtbl = g_vtableAccmiss;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
