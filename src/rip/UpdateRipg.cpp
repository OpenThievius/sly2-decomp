// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rip.h"
#include "clock.h"
extern "C" int FIsLoInWorld(LO *);
extern "C" int FIsDlEmpty__FP2DL(DL *);
extern "C" void BounceRipgRips__FP4RIPG(RIPG *);
extern "C" void AddRipRef__FP3RIP(RIP *);
extern "C" void ReleaseRip(RIP *);

/* Updates every effect that has started, then collides them; an owner that left the world or has none left is removed. */
extern "C" void UpdateRipg__FP4RIPG(RIPG *owner)
{
    DLI iterator;
    PushDli(&iterator, &owner->rips);
    for (RIP *effect = (RIP *)PvStep(&iterator); effect != 0; effect = (RIP *)PvStep(&iterator)) {
        float now = g_2dded0.t;
        float start = effect->tStart;
        if (now <= start) {
        } else {
            AddRipRef__FP3RIP(effect);
            effect->Update();
            ReleaseRip(effect);
        }
    }
    if (FIsLoInWorld(owner) == 0 || FIsDlEmpty__FP2DL(&owner->rips) != 0)
        owner->Remove();
    else
        BounceRipgRips__FP4RIPG(owner);
    PopDli(&iterator);
}
