// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "asega.h"
#include "sly2.h"
extern float g_2ddf10;
extern "C" {
void HandleAsegaEvents(ASEGA *);
s32 FAsegaGone(ASEGA *asega);
void RetractAsega(ASEGA *);
}
#define MIN_PLAY_RATE 0.0001f
#define ASEG_REAL_TIME 0x100 // the animation plays on the real frame length

// Bit 0 of the word is set when it holds the flags themselves, else it points to them.
static inline unsigned GrfValue(ASEG *aseg)
{
    unsigned value = aseg->grfSw;
    if (!(value & 1))
        return aseg->pgrfentry->grf;
    return value;
}
extern "C" void UpdateAsega(ASEGA *asega)
{
    if (__builtin_fabsf(asega->svtLocal) < MIN_PLAY_RATE)
        return;
    ASEGAHOLD hold(asega);
    unsigned grf = GrfValue(asega->paseg);
    if (grf & ASEG_REAL_TIME)
        asega->tLocal = asega->tLocal + asega->svtLocal * g_2ddf10;
    else
        asega->tLocal = asega->tLocal + asega->svtLocal * g_2dded0.dt;
    HandleAsegaEvents(asega);
    if (FAsegaGone(asega))
        return;
    int wrapped = FWrapAsegaTime(asega, &asega->tLocal, &asega->svtLocal);
    if (wrapped) {
        if (asega->grfapl & 8)
            asega->iea = asega->svtLocal <= 0.0f ? asega->paseg->iea : 0;
    }
    if (wrapped) {
        asega->PostMessage(3, asega);
        if (FAsegaGone(asega))
            return;
    }
    HandleAsegaEvents(asega);
    if (FAsegaGone(asega))
        return;
    if (wrapped && (asega->grfapl & 0x38) == 0)
        RetractAsega(asega);
    for (PARTLINK *plink = asega->plink; plink != 0; plink = plink->pnext)
        plink->psink->Slot2(plink->nTarget, 0, asega->tLocal, asega->svtLocal);
}
