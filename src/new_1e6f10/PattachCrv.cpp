// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
extern "C" void *__builtin_new(unsigned);
extern "C" ROPESIM *ConstructRopeSim(ROPESIM *prope, CRV *pcrv);
extern "C" void MeasureCrv(CRV *);
extern "C" void SetAloFreezeMode(LO *plo, int freezeMode);

/* the object's flags are in grfSw while bit 0 is set, else in its entry of the world's table */
static inline void ClearGrf(CRV *pcrv, unsigned mask)
{
    unsigned grfSw = pcrv->grfSw;
    if (((grfSw ^ 1) & 1) != 0) {
        pcrv->pgrfentry->grf &= ~mask;
    } else {
        pcrv->grfSw = grfSw & ~mask;
    }
}
static inline void SetGrf(CRV *pcrv, unsigned mask)
{
    unsigned grfSw = pcrv->grfSw;
    if (((grfSw ^ 1) & 1) != 0) {
        pcrv->pgrfentry->grf |= mask;
    } else {
        pcrv->grfSw = grfSw | mask;
    }
}

extern "C" ROPESIM *PattachCrv(CRV *pcrv, int n)
{
    if (pcrv->pattach == 0) {
        void *pnew = __builtin_new(0x90);
        pcrv->pattach = (ROPESIM *)ConstructRopeSim((ROPESIM *)pnew, pcrv);
        MeasureCrv(pcrv);
        SetAloFreezeMode(pcrv, 0);
        ClearGrf(pcrv, 0x20);
        SetGrf(pcrv, 0xC);
    } else if (n == 1) {
        SetAloFreezeMode(pcrv, 0);
        SetGrf(pcrv, 4);
    }
    return pcrv->pattach;
}
