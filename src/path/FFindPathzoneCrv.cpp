// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "crv.h"
#include "pathzone.h"
extern "C" {
int CposFindPath__FP2CGP6VECTORT1iT1(CG *, void *, void *, int, int);
void MeasureCrv(CRV *);
}

extern "C" int FFindPathzoneCrv(PATHZONE *ppathzone, void *pFrom, void *pTo, CRV *pcrv)
{
    int cpos = CposFindPath__FP2CGP6VECTORT1iT1(&ppathzone->cg, pFrom, pTo, 0x10, (int)(sptr)pcrv->apos);
    if (cpos < 2) return 0;
    pcrv->ccv = cpos;
    MeasureCrv(pcrv);
    return 1;
}
