// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableObstacle[];

extern "C" void *NewObstacle(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x1F0);
    pobject->pvtbl = g_vtableObstacle;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
