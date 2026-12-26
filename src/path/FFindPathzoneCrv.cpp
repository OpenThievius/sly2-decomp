#include "types.h"
#include "crv.h"
// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" {
int CposFindPath__FP2CGP6VECTORT1iT1(void *, void *, void *, int, int);
void MeasureCrv(void *);
}

extern "C" int FFindPathzoneCrv(char *pcg, void *pFrom, void *pTo, CRV *pcrv)
{
    int cSteps = CposFindPath__FP2CGP6VECTORT1iT1(pcg + 0xE0, pFrom, pTo, 0x10, (int)(sptr)pcrv->apos);
    if (cSteps < 2) return 0;
    pcrv->ccv = cSteps;
    MeasureCrv(pcrv);
    return 1;
}
