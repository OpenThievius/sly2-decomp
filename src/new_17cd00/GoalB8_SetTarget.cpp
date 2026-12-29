// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
f32 SMaxCrv(struct CRV *crv);
f32 SMinCrv(struct CRV *crv);
void GoalCrvRun_SetState(GOALB8 *, int);
void GoalB8_SetTarget(GOALB8 *pgoal, int fMax) {
    void *pcrv = GOAL_GUARD(pgoal)->ptargetPath;
    if (fMax != 0) {
        pgoal->sTarget = SMaxCrv((CRV *)pcrv);
    } else {
        pgoal->sTarget = SMinCrv((CRV *)pcrv);
    }
    STEPGUARD *pguard = GOAL_GUARD(pgoal);
    pguard->nPath = pguard->sPath < pgoal->sTarget;
    GoalCrvRun_SetState(pgoal, 0);
}
}
