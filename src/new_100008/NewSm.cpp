// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableSm[];

extern "C" void *NewSm(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x80);
    pobject->pvtbl = g_vtableSm;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
