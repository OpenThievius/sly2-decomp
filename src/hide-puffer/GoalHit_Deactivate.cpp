// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "sw.h"

extern "C" void func_00174B28(struct GOALANIM *goal);
extern "C" void ReplaceSwHitFx(SW *, int, QW, STEPGUARD *, HITFX **);
extern "C" SW B_003DD490;
extern "C" QW g_2a2dd0;

extern "C" void GoalHit_Deactivate(GOALHIT *pgoal)
{
    func_00174B28(pgoal);
    ReplaceSwHitFx(&B_003DD490, -1, g_2a2dd0, 0, &GOAL_GUARD(pgoal)->phitfx);
}
