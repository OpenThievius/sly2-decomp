// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
#include "sw.h"
extern "C" {
extern SW B_003DD490;
void func_00174950(GOALANIM *goal);
void GoalFlinch_SetState(GOALFLINCH *, int);
void ResetSensorStates(SENSOR *);
struct LO;
s128 PosLoWorld(LO *plo);
void ReplaceSwHitFx(SW *, int, QW, STEPGUARD *, HITFX **);
void func_0017A4E8(GOALFLINCH *pgoal) {
    func_00174950(pgoal);
    GoalFlinch_SetState(pgoal, 0);
    ResetSensorStates(GOAL_GUARD(pgoal)->psensor);
    ReplaceSwHitFx(&B_003DD490, 1, PosLoWorld(GOAL_GUARD(pgoal)), GOAL_GUARD(pgoal), &GOAL_GUARD(pgoal)->phitfx);
}
}
