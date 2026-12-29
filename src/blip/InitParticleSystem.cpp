// SPDX-License-Identifier: GPL-3.0-or-later
#include "blip.h"
#include "swheaps.h"
extern "C" void InitXfm(BLIPG *);
extern "C" void InitDl__FP2DLi(DL *, int);
extern "C" void SetAloFreezeMode(LO *plo, int freezeMode);

#define LO_FLAGS_IN_PLACE 1 /* grfSw holds the flags itself; else entry points at them */
#define LO_FLAGS_BLIPG 0xE

extern "C" void InitParticleSystem(BLIPG *blipg)
{
    InitXfm(blipg);
    InitDl__FP2DLi(&blipg->dlBlips, BLIP_DLE_OFFSET);
    blipg->oid = -1;
    blipg->LO::radius = 1.0e10f;
    SetAloFreezeMode(blipg, 1);
    u32 flags = blipg->grfSw;
    if (!(flags & LO_FLAGS_IN_PLACE)) {
        GRFENTRY *entry = blipg->pgrfentry;
        entry->grf = (entry->grf & LO_FLAGS_IN_PLACE) | LO_FLAGS_BLIPG;
    } else {
        blipg->grfSw = (flags & LO_FLAGS_IN_PLACE) | LO_FLAGS_BLIPG;
    }
}
