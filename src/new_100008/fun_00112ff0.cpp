// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002CA490[];

extern "C" void *func_00112FF0(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x30);
    pobject->pvtbl = D_002CA490;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
