// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002DC550[];

extern "C" void *func_00111438(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x180);
    pobject->pvtbl = D_002DC550;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
