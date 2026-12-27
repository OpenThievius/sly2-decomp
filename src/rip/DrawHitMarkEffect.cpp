// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "hitmark.h"

extern "C" {
QW ConvertXfPos(XF *, XF *, QW);
MATRIX3Q ConvertXfMat(XF *, XF *, MATRIX3Q *);
int DrawEffectAt(RIP *, QW, MATRIX3Q *);
}

/* Draws the hit mark where the object it is on has carried it. */
void DrawHitMarkEffect(STUCK *effect)
{
    QW pos = ConvertXfPos(effect->anchor, 0, effect->pos);
    MATRIX3Q rotation;
    MATRIX3Q converted = ConvertXfMat(effect->anchor, 0, &effect->rotation);
    rotation = converted;
    DrawEffectAt(effect, pos, &rotation);
}
