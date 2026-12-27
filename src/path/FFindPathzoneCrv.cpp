// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "crv.h"
#include "pathzone.h"
#include "vu.h"
extern "C" {
int CposFindPath__FP2CGP6VECTORT1iT1(CG *, QW, QW, int, VU_VECTOR *);
void MeasureCrv(CRV *);
}

extern "C" int FFindPathzoneCrv(PATHZONE *ppathzone, QW posFrom, QW posTo, CRV *pcrv)
{
    int cpos = CposFindPath__FP2CGP6VECTORT1iT1(&ppathzone->cg, posFrom, posTo, 0x10, (VU_VECTOR *)pcrv->apos);
    if (cpos < 2) return 0;
    pcrv->ccv = cpos;
    MeasureCrv(pcrv);
    return 1;
}
