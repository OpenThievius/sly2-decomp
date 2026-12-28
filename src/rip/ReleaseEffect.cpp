// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"
#include "sly2.h"
#include "rip.h"
extern SW g_sw;

#define MESSAGE_EFFECT_ENDED 8

/* Gives up one use of the effect. The last one releases it: its own release function runs, each subscriber is told and its slots are freed. */
extern "C" void ReleaseEffect(RIP *effect)
{
    if (--effect->cref != 0)
        return;
    effect->Release();
    RIPSUB *subscriber = effect->psub;
    while (subscriber != 0) {
        subscriber->plo->HandleMessage(MESSAGE_EFFECT_ENDED, effect);
        RIPSUB *next = subscriber->psubNext;
        FreeSlotheapPv(&g_sw.slotheapSubscriber, subscriber);
        subscriber = next;
    }
    effect->psub = 0;
    FreeSlotheapPv(&g_sw.slotheapRip, effect);
}
