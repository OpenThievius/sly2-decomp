// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGoalFollowCrv[];

extern "C" void *NewGoalFollowCrv(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xC0);
    pobject->pvtbl = g_vtableGoalFollowCrv;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
