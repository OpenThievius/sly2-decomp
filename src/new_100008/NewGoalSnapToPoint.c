// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

void ClearGoalTarget(struct GOALTARGET *ptarget);
extern char D_002CFC20[];

void *NewGoalSnapToPoint(void)
{
    NEWSUB30 *pobject = (NEWSUB30 *)__builtin_new(0x50);
    pobject->basic.pvtbl = D_002CFC20;
    pobject->basic.field_0x0 = 0;
    pobject->basic.psidebag = 0;
    ClearGoalTarget((struct GOALTARGET *)pobject->sub_0x30);
    return pobject;
}
