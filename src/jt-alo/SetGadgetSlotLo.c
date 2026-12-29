// SPDX-License-Identifier: GPL-3.0-or-later
#include "slyview.h"

struct BASIC;

struct BASIC;
void SubscribeLoObject(struct BASIC *plo, struct BASIC *ploTarget);
void UnsubscribeLoObject(struct BASIC *plo, struct BASIC *ploTarget);

void SetGadgetSlotLo(struct LO *ploSubscriber, struct GADGETSLOTVIEW *pslot, struct LO *plo) {
    struct LO *ploOld;

    ploOld = pslot->plo;
    if (ploOld != 0) {
        UnsubscribeLoObject(ploOld, ploSubscriber);
        pslot->plo = 0;
    }
    if (plo != 0) {
        pslot->plo = plo;
        SubscribeLoObject((struct BASIC *)plo, (struct BASIC *)ploSubscriber);
    }
}
