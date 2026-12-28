// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002CA300[];

extern "C" void *func_00112820(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xE0);
    pobject->pvtbl = D_002CA300;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
