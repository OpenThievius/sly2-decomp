// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
extern "C" {

struct GEOM;
struct SO;
GEOM *PpartFindAlo(SO *pso, int alo);
void SetStepHullPart(STEP *pstep, GEOM *pgeomSource, int fRecompute);

void SetStepHullPartByOid(STEP *pstep, s32 key, s32 arg2) {
    GEOM *palo = PpartFindAlo(pstep, key);
    if (palo != 0) {
        SetStepHullPart(pstep, palo, arg2);
    }
}
}
