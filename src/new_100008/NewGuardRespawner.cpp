// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGuardRespawner[];

extern "C" void *NewGuardRespawner(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x60);
    pobject->pvtbl = g_vtableGuardRespawner;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
