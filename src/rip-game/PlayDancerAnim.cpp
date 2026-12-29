// SPDX-License-Identifier: GPL-3.0-or-later
#include "dancer.h"
extern "C" void ApplyAsegToHandle(float, float, void *, DANCER *, unsigned, ASEGA **);

/* Plays an animation on the dancer from its start at normal speed; none stops the one it plays. */
extern "C" void PlayDancerAnim(DANCER *dancer, void *animation, unsigned flags)
{
    ApplyAsegToHandle(0.0f, 1.0f, animation, dancer, flags | 1, &dancer->pasega);
}
