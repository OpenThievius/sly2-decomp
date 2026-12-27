// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rip.h"
#include "matrix3q.h"
int DrawEffectAt(RIP *effect, QW pos, MATRIX3Q *rotation);
extern "C" {
}

/* Draws the effect where it is, and removes it when there is nothing left to draw. */
extern "C" void DrawEffect(RIP *effect)
{
    QW pos = effect->pos;
    MATRIX3Q rotation = effect->rotation;
    if (DrawEffectAt(effect, pos, &rotation) == 0)
        RemoveRip(effect);
}
