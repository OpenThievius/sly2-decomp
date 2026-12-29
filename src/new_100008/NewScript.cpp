// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableScript[];

extern "C" void *NewScript(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x60);
    pobject->pvtbl = g_vtableScript;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
