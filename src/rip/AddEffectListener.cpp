/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "rip.h"
extern SW B_003DD490;
extern "C" {
void *PvAllocSlotheapImpl(struct SLOTHEAP *slotheap);

/* Has the object told when the effect ends (ReleaseEffect). */
void AddEffectListener(struct RIP *effect, struct LO *object) {
    struct RIPSUB *subscriber = (struct RIPSUB *)PvAllocSlotheapImpl(&B_003DD490.slotheapSubscriber);
    subscriber->plo = object;
    subscriber->psubNext = effect->psub;
    effect->psub = subscriber;
}
}
