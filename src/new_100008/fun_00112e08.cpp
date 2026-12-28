// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002D93C0[];

extern "C" void *func_00112E08(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x70);
    pobject->pvtbl = D_002D93C0;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
