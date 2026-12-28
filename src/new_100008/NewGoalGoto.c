// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

struct GOALTARGET;
void ClearGoalTarget(struct GOALTARGET *ptarget);
extern char D_002CFE20[];

void *NewGoalGoto(void)
{
    NEWSUB3 *pobject = (NEWSUB3 *)__builtin_new(0xD0);
    pobject->basic.pvtbl = D_002CFE20;
    pobject->basic.field_0x0 = 0;
    pobject->basic.psidebag = 0;
    ClearGoalTarget((struct GOALTARGET *)pobject->sub_0x40);
    ClearGoalTarget((struct GOALTARGET *)pobject->sub_0x60);
    ClearGoalTarget((struct GOALTARGET *)pobject->sub_0x80);
    return pobject;
}
