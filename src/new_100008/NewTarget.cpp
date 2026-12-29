// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableTarget[];

extern "C" void *NewTarget(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x100);
    pobject->pvtbl = g_vtableTarget;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
