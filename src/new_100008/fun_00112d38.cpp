// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002CF378[];

extern "C" void *func_00112D38(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x100);
    pobject->pvtbl = D_002CF378;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
