// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
float SMaxCrv(void *);
float SMinCrv(void *);
void GoalCrvRun_SetState(GOALB8 *, int);
void GoalB8_SetTarget(GOALB8 *pgoal, int fMax) {
    void *pcrv = GOAL_GUARD(pgoal)->ptargetPath;
    if (fMax != 0) {
        pgoal->sTarget = SMaxCrv(pcrv);
    } else {
        pgoal->sTarget = SMinCrv(pcrv);
    }
    STEPGUARD *pguard = GOAL_GUARD(pgoal);
    pguard->nPath = pguard->sPath < pgoal->sTarget;
    GoalCrvRun_SetState(pgoal, 0);
}
}
