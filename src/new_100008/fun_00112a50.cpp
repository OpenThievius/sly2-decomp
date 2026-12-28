// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002DA840[];

extern "C" void *func_00112A50(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xD0);
    pobject->pvtbl = D_002DA840;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
