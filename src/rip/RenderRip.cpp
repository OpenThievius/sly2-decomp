// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rip.h"
#include "matrix3q.h"
extern "C" {
int FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(RIP *, QW, MATRIX3Q *);
void RemoveRip(RIP *);
}

/* Draws the effect where it is, and removes it when there is nothing left to draw. */
extern "C" void RenderRip(RIP *effect)
{
    QW pos = effect->pos;
    MATRIX3Q rotation;
    rotation.row[0] = effect->field_0x40;
    rotation.row[1] = effect->field_0x50;
    rotation.row[2] = effect->field_0x60;
    if (FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(effect, pos, &rotation) == 0)
        RemoveRip(effect);
}
