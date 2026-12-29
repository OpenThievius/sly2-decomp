// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"
#include "step.h"

struct SO;
extern "C" void WakeSo(SO *pso);
extern "C" void ResetGuardHeading(GUARDHEADING *pheading, struct GOALANIM *pgoal)
{
    pheading->field_0x0 = 0;
    s32 *word = (s32 *)&pheading->pstep->velGoal;
    pheading->fHold = 0;
    word[2] = 0;
    word[1] = 0;
    word[0] = 0;
    WakeSo(pheading->pstep);
}
