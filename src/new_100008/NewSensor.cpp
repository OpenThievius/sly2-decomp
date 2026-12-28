// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char D_002CDBA0[];

extern "C" void *NewSensor(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x180);
    pobject->pvtbl = D_002CDBA0;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
