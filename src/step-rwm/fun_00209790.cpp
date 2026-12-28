// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"
#include "step.h"

struct SO;
extern "C" void func_001F5078(SO *pso);
extern "C" void func_00209790(GUARDHEADING *pheading, struct GOALANIM *pgoal)
{
    pheading->field_0x0 = 0;
    s32 *word = (s32 *)&pheading->pstep->velGoal;
    pheading->fHold = 0;
    word[2] = 0;
    word[1] = 0;
    word[0] = 0;
    func_001F5078(pheading->pstep);
}
