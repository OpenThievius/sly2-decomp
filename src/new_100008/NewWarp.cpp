// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableWarp[];

extern "C" void *NewWarp(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x190);
    pobject->pvtbl = g_vtableWarp;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
