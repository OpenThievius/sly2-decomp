// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002C94A0[];

extern "C" void *func_00112FB8(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xB0);
    pobject->pvtbl = D_002C94A0;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
