// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002D0930[];

extern "C" void *func_00113190(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xC0);
    pobject->pvtbl = D_002D0930;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
