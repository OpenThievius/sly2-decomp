// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002D3200[];

extern "C" void *func_001113C8(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xF0);
    pobject->pvtbl = D_002D3200;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
