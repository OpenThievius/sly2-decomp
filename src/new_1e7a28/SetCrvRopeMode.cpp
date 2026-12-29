// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
#include "grfentry.h"
#include "ropesim.h"
extern "C" ROPESIM *PattachCrv(CRV *, int);
extern "C" void SetAloFreezeMode(LO *plo, int freezeMode);

static inline void SetFlags(CRV *pcrv, unsigned mask)
{
    if (((pcrv->grfSw ^ 1) & 1) != 0)
        pcrv->pgrfentry->grf |= mask;
    else
        pcrv->grfSw |= mask;
}

static inline void ClearFlags(CRV *pcrv, unsigned mask)
{
    if (((pcrv->grfSw ^ 1) & 1) != 0)
        pcrv->pgrfentry->grf &= ~mask;
    else
        pcrv->grfSw &= ~mask;
}

extern "C" void SetCrvRopeMode(CRV *pcrv, int mode)
{
    if (mode != -1) {
        PattachCrv(pcrv, 1);
        SetAloFreezeMode(pcrv, 0);
        ClearFlags(pcrv, 0x20u);
        SetFlags(pcrv, 0xCu);
    } else {
        SetAloFreezeMode(pcrv, 0);
        SetFlags(pcrv, 0x20u);
        ClearFlags(pcrv, 0xCu);
    }
    if (pcrv->pattach != 0)
        pcrv->pattach->mode = mode;
}
