// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
struct XF;
struct RIP;

/* a hit mark: rip.h's RIP and, from 0xF0, the transform its place is given in (CreateStuck) */
struct STUCK {
    u8 unknown_0x0[0x40];
    MATRIX3Q rotation;
    QW pos;
    u8 unknown_0x80[0x70];
    int anchor;
};
extern "C" {
QW ConvertXfPos(int, XF *, QW);
MATRIX3Q ConvertXfMat(int, XF *, MATRIX3Q *);
int FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(void *, QW, MATRIX3Q *);
}

/* Draws the hit mark where the object it is on has carried it. */
void RenderStuck__FP5STUCKP2CM(STUCK *effect)
{
    QW pos = ConvertXfPos(effect->anchor, 0, effect->pos);
    MATRIX3Q rotation;
    MATRIX3Q converted = ConvertXfMat(effect->anchor, 0, &effect->rotation);
    rotation = converted;
    FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(effect, pos, &rotation);
}
