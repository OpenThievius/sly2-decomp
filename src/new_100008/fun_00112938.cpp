// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002DCF00[];

extern "C" void *func_00112938(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x900);
    pobject->pvtbl = D_002DCF00;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
