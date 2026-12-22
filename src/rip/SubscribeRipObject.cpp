/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "rip.h"
extern SW B_003DD490;
extern "C" {
void *PvAllocSlotheapImpl(struct SLOTHEAP *pslotheap);

void SubscribeRipObject(struct RIP *rip, struct LO *plo) {
    struct RIPSUB *psub = (struct RIPSUB *)PvAllocSlotheapImpl(&B_003DD490.slotheapSubscriber);
    psub->plo = plo;
    psub->psubNext = rip->psub;
    rip->psub = psub;
}
}
