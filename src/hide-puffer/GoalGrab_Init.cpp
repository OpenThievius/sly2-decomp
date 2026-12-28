// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" void GoalAnim_Init(GOALANIM *);
extern "C" void GoalGrab_Init(GOALGRAB *pgoal)
{
    GoalAnim_Init(pgoal);
    pgoal->sgs = 0x17;
    pgoal->phase = -1;
}
