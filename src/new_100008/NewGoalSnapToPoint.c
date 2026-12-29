// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

void ClearGoalTarget(struct GOALTARGET *ptarget);
extern char g_vtableGoalSnapToPoint[];

void *NewGoalSnapToPoint(void)
{
    NEWSUB30 *pobject = (NEWSUB30 *)__builtin_new(0x50);
    pobject->basic.pvtbl = g_vtableGoalSnapToPoint;
    pobject->basic.field_0x0 = 0;
    pobject->basic.psidebag = 0;
    ClearGoalTarget((struct GOALTARGET *)pobject->sub_0x30);
    return pobject;
}
