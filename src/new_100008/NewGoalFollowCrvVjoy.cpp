// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGoalFollowCrvVjoy[];

extern "C" void *NewGoalFollowCrvVjoy(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xE0);
    pobject->pvtbl = g_vtableGoalFollowCrvVjoy;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
