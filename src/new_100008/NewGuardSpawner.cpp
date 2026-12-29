// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGuardSpawner[];

extern "C" void *NewGuardSpawner(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xB0);
    pobject->pvtbl = g_vtableGuardSpawner;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
