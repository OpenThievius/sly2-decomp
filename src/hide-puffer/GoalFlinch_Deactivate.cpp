/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goal.h"
#include "stepguard.h"
#include "sw.h"

extern "C" {
void GoalFlinch_SetState(GOAL *, int);
void ReplaceSwHitFx(SW *, int, QW, void *, HITFX **);
void GoalAnim_Deactivate(struct GOALANIM *goal);
extern SW g_sw;
extern QW g_2a2dd0;
}

extern "C" void GoalFlinch_Deactivate(GOAL *pgoal)
{
    GoalAnim_Deactivate((GOALANIM *)pgoal);
    GoalFlinch_SetState(pgoal, -1);
    ReplaceSwHitFx(&g_sw, -1, g_2a2dd0, 0, &((STEPGUARD *)pgoal->pstep)->phitfx);
}
