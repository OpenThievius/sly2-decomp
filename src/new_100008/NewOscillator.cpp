// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableOscillator[];

extern "C" void *NewOscillator(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x900);
    pobject->pvtbl = g_vtableOscillator;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
