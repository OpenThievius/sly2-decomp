// SPDX-License-Identifier: GPL-3.0-or-later
#include "rip.h"
#include "clock.h"
struct CM;
extern "C" void RenderRip(RIP *effect);

/* Draws a delayed effect once it has started. */
extern "C" void RenderMatch__FP5MATCHP2CM(RIP *effect, CM *camera)
{
    float now = g_2dded0.t;
    float start = effect->tStart;
    if (now < start)
        return;
    RenderRip(effect);
}
