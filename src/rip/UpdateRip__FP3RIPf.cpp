// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rip.h"
#include "clock.h"
extern "C" void RemoveRip(RIP *effect);

#define RIPG_KIND_COLLIDING 1 /* an owner whose effects collide (BounceRipgRips) */

/* Removes the effect once its life is over; else tells it whether it is inside its target. */
void UpdateRip(RIP *effect, float dt)
{
    if (effect->dtLifetime < g_2dded0.t - effect->tStart) {
        RemoveRip(effect);
        return;
    }
    if (effect->pripg->kind == RIPG_KIND_COLLIDING)
        return;
    SO *target = effect->psoTouch;
    if (target == 0)
        return;
    if (target->pphys == 0)
        return;
    int insideTarget = 0;
    if ((int)(target->grfo >> 60) & 1) {
        if (target->Slot73(effect->pos) != 0)
            insideTarget = 1;
    }
    effect->Touch(insideTarget);
}
