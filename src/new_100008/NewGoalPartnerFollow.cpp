// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGoalPartnerFollow[];

extern "C" void *NewGoalPartnerFollow(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0xA0);
    pobject->pvtbl = g_vtableGoalPartnerFollow;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
