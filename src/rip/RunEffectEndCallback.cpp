// SPDX-License-Identifier: GPL-3.0-or-later
#include "rip.h"
#include "clock.h"
#include "bytes8.h"
#ifdef __mips__
struct ARRIVETARGET { virtual void v0(); int pad; };
typedef void (ARRIVETARGET::*PMF)(void *);

/* the flight an effect in camera space is given: the function it ends with */
struct CALLBACKBLOCK { u8 unknown_0x0[0x60]; BYTES8 onArrive; };
#else
#include "dprize.h"
struct ARRIVETARGET;
typedef RIPHUDSPOTPARAM CALLBACKBLOCK;
#endif
struct CALLBACKRIP : RIP {
    /* 0xF0 */ CALLBACKBLOCK *flight;
    /* 0xF4 */ ARRIVETARGET *receiver; /* the object onArrive is called on */
    /* 0xF8 */ void *argument;
};

/* Once its life is over, calls the function its flight ends with and removes the effect. */
extern "C" void RunEffectEndCallback(CALLBACKRIP *effect, float dt)
{
    if (effect->dtLifetime < g_2dded0.t - effect->tStart) {
#ifdef __mips__
        PMF pmf;
        *(BYTES8 *)&pmf = effect->flight->onArrive;
        (effect->receiver->*pmf)(effect->argument);
#else
        /* the block holds the whole PMF (RIPHUDSPOTPARAM); both variants name a plain function (index -1) */
        const PMF *pmf = &effect->flight->pmf;
        if (pmf->index != -1)
            __builtin_trap();
        ((void (*)(void *, void *))pmf->pfn_or_delta2.pfn)((char *)effect->receiver + pmf->delta, effect->argument);
#endif
        RemoveRip(effect);
    }
}
