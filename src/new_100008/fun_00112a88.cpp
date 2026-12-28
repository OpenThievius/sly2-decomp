// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002CD5B8[];

extern "C" void *func_00112A88(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x10B0);
    pobject->pvtbl = D_002CD5B8;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
