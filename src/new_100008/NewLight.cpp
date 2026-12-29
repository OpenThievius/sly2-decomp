// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableLight[];

extern "C" void *NewLight(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x170);
    pobject->pvtbl = g_vtableLight;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
