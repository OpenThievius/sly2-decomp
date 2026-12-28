/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "bentleyview.h"

struct LO;

s32 FGadgetObjKept(struct GADGETOBJ *pgadget);
void UnlockLeaseOfPlo(void *ppool, void *plo);
void SetGadgetSlotLo(void *pbentley, struct BENTLEYSLOTVIEW *pslot, void *plo);

void ReleaseBentleyGadget(struct BENTLEYVIEW *pbentley) {
    if (FGadgetObjKept(pbentley->ploGadget) != 0) {
        pbentley->ploGadget->powner = pbentley;
        SetGadgetSlotLo((struct LO *)pbentley, pbentley->pslotActive, pbentley->ploGadget);
    }
    UnlockLeaseOfPlo(pbentley->pslotActive->ppool, pbentley->ploGadget);
    pbentley->ploGadget = 0;
    pbentley->pslotActive = 0;
}
