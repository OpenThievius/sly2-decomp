// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
#include "sw.h"
extern "C" {
extern SW g_sw;
void GoalAnim_Activate(GOALANIM *goal);
void GoalFlinch_SetState(GOALFLINCH *, int);
void ResetSensorStates(SENSOR *);
struct LO;
s128 PosLoWorld(LO *plo);
void ReplaceSwHitFx(SW *, int, QW, void *, HITFX **);
void GoalFlinch_Activate(GOALFLINCH *pgoal) {
    GoalAnim_Activate(pgoal);
    GoalFlinch_SetState(pgoal, 0);
    ResetSensorStates(GOAL_GUARD(pgoal)->psensor);
    ReplaceSwHitFx(&g_sw, 1, PosLoWorld(GOAL_GUARD(pgoal)), GOAL_GUARD(pgoal), &GOAL_GUARD(pgoal)->phitfx);
}
}
