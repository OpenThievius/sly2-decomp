// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "sw.h"

extern "C" void GoalAnim_Deactivate(struct GOALANIM *goal);
extern "C" void ReplaceSwHitFx(SW *, int, QW, void *, HITFX **);
extern "C" SW g_sw;
extern "C" QW g_2a2dd0;

extern "C" void GoalHit_Deactivate(GOALHIT *pgoal)
{
    GoalAnim_Deactivate(pgoal);
    ReplaceSwHitFx(&g_sw, -1, g_2a2dd0, 0, &GOAL_GUARD(pgoal)->phitfx);
}
