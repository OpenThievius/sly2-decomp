// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableEyes[];

extern "C" void *NewEyes(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x80);
    pobject->pvtbl = g_vtableEyes;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
