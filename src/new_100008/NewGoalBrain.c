// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

void *memset(void *, int, unsigned int);
extern char g_vtableGoalBrain[];

void *NewGoalBrain(void)
{
    NEWCLEARED30 *pobject = (NEWCLEARED30 *)__builtin_new(0xB0);
    pobject->basic.pvtbl = g_vtableGoalBrain;
    pobject->basic.field_0x0 = 0;
    pobject->basic.psidebag = 0;
    memset(pobject->cleared_0x30, 0, 0x70);
    return pobject;
}
