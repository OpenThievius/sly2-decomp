// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableZoneScriptBeh[];

extern "C" void *func_00113468(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x40);
    pobject->pvtbl = g_vtableZoneScriptBeh;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
