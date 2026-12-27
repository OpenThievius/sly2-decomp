// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
float SMaxCrv(void *);
float SMinCrv(void *);
void func_0017CD00(GOALB8 *, int);
void func_0017CDB8(GOALB8 *pgoal, int fMax) {
    void *pcrv = GOAL_GUARD(pgoal)->ptargetPath;
    if (fMax != 0) {
        pgoal->sTarget = SMaxCrv(pcrv);
    } else {
        pgoal->sTarget = SMinCrv(pcrv);
    }
    STEPGUARD *pguard = GOAL_GUARD(pgoal);
    pguard->nPath = pguard->sPath < pgoal->sTarget;
    func_0017CD00(pgoal, 0);
}
}
