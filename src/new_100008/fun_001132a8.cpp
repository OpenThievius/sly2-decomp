// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002D0728[];

extern "C" void *func_001132A8(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xC0);
    pobject->pvtbl = D_002D0728;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
