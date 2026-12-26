// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "hitmark.h"
struct XF;

extern "C" {
QW ConvertXfPos(int, XF *, QW);
MATRIX3Q ConvertXfMat(int, XF *, MATRIX3Q *);
int DrawEffectAt(void *, QW, MATRIX3Q *);
}

/* Draws the hit mark where the object it is on has carried it. */
void DrawHitMarkEffect(STUCK *effect)
{
    QW pos = ConvertXfPos(effect->anchor, 0, effect->pos);
    MATRIX3Q rotation;
    MATRIX3Q converted = ConvertXfMat(effect->anchor, 0, (MATRIX3Q *)&effect->field_0x40);
    rotation = converted;
    DrawEffectAt(effect, pos, &rotation);
}
