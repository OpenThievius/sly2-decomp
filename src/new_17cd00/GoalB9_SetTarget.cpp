// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goalb9.h"
extern "C" {
f32 SMaxCrv(void *);
f32 SMinCrv(void *);
void GoalB9_SetState(GOALB9 *pgoal, int state);

void GoalB9_SetTarget(GOALB9 *pgoal, s32 fMax) {
    void *pcrv = GOAL_GUARD(pgoal)->ptargetPath;
    if (fMax != 0) {
        pgoal->sCrv = SMaxCrv(pcrv);
    } else {
        pgoal->sCrv = SMinCrv(pcrv);
    }
    STEPGUARD *pguard = GOAL_GUARD(pgoal);
    pguard->nPath = pguard->sPath < pgoal->sCrv;
    GoalB9_SetState(pgoal, 0);
}
}
