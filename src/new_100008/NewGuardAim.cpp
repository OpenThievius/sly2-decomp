// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGuardAim[];

extern "C" void *NewGuardAim(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xD0);
    pobject->pvtbl = g_vtableGuardAim;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
