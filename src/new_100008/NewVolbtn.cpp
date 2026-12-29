// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableVolbtn[];

extern "C" void *NewVolbtn(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x2D0);
    pobject->pvtbl = g_vtableVolbtn;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
