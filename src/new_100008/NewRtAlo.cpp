// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableRtAlo[];

extern "C" void *NewRtAlo(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x130);
    pobject->pvtbl = g_vtableRtAlo;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
