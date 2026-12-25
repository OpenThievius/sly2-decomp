// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "sly2.h"
#include "rip.h"
extern SW B_003DD490;
struct SLOTHEAP;
extern "C" void FreeSlotheapPv(SLOTHEAP *heap, void *item);

#define MESSAGE_EFFECT_ENDED 8

/* Gives up one use of the effect. The last one releases it: its own release function runs, each subscriber is told and its slots are freed. */
void ReleaseEffect(RIP *effect)
{
    int usesLeft = effect->cref - 1;
    effect->cref = usesLeft;
    if (usesLeft != 0)
        return;
    effect->Release();
    RIPSUB *subscriber = effect->psub;
    if (subscriber != 0) {
        do {
            LO *object = subscriber->plo;
            object->HandleMessage(MESSAGE_EFFECT_ENDED, effect);
            RIPSUB *next = subscriber->psubNext;
            FreeSlotheapPv(&B_003DD490.slotheapSubscriber, subscriber);
            subscriber = next;
        } while (subscriber != 0);
    }
    effect->psub = 0;
    FreeSlotheapPv(&B_003DD490.slotheapRip, effect);
}
