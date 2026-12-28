/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "rip.h"
#include "slotheaps.h"
extern SW g_sw;
extern "C" {

/* Has the object told when the effect ends (ReleaseEffect). */
void AddEffectListener(struct RIP *effect, struct LO *object) {
    struct RIPSUB *subscriber = (struct RIPSUB *)PvAllocSlotheapImpl(&g_sw.slotheapSubscriber);
    subscriber->plo = object;
    subscriber->psubNext = effect->psub;
    effect->psub = subscriber;
}
}
