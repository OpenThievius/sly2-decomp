// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
float SMaxCrv(void *);
float SMinCrv(void *);
void func_0017CD00(GOALB8 *, int);
void func_0017CDB8(GOALB8 *obj, int useMax) {
    void *curve = ((STEPGUARD *)obj->pstep)->ptargetPath;
    if (useMax != 0) {
        obj->sTarget = SMaxCrv(curve);
    } else {
        obj->sTarget = SMinCrv(curve);
    }
    STEPGUARD *owner = (STEPGUARD *)obj->pstep;
    owner->nPath = owner->sPath < obj->sTarget;
    func_0017CD00(obj, 0);
}
}
