// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableLoop[];

extern "C" void *NewLoop(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x70);
    pobject->pvtbl = g_vtableLoop;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
