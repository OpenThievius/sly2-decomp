// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableXfm[];

extern "C" void *func_00110B10(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xE0);
    pobject->pvtbl = g_vtableXfm;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
