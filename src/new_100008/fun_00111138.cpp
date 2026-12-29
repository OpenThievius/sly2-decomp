// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableEmitter[];

extern "C" void *func_00111138(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x160);
    pobject->pvtbl = g_vtableEmitter;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
