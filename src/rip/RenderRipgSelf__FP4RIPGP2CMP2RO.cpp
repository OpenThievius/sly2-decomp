// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rip.h"
#include "clock.h"
struct CM;
struct RO;

/* Draws every effect of the owner that has started. */
extern "C" void RenderRipgSelf__FP4RIPGP2CMP2RO(RIPG *owner, CM *camera, RO *drawing)
{
    DLI iterator;
    PushDli(&iterator, &owner->rips);
    for (RIP *effect = (RIP *)PvStep(&iterator); effect != 0; effect = (RIP *)PvStep(&iterator)) {
        float now = g_2dded0.t;
        float start = effect->tStart;
        if (now <= start) {
        } else
            effect->Slot6();
    }
    PopDli(&iterator);
}
