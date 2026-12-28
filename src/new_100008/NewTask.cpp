// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002CF1E8[];

extern "C" void *NewTask(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x110);
    pobject->pvtbl = D_002CF1E8;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
