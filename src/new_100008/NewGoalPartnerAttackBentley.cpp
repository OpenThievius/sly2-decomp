// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableGoalPartnerAttackBentley[];

extern "C" void *NewGoalPartnerAttackBentley(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x40);
    pobject->pvtbl = g_vtableGoalPartnerAttackBentley;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
