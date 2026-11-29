// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "sly2.h"
#include "rip.h"
#include "matrix3q.h"
#include "cm.h"
extern "C" QW g_2a2dc0;
extern CM B_002DDF40;
extern "C" int FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(RIP *, QW, MATRIX3Q *);
extern "C" MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
struct FLYING : RIP {
    u8 unknown_0xF0[0x0];
    s32 field_0xF0;
    s32 field_0xF4;
};
void RenderFlying__FP6FLYINGP2CM(FLYING *flying)
{
    MATRIX3Q mat;
    QW up;
    if (flying->field_0xF4 != 0) {
        VectorHolder scale = VectorHolderFromFloat(-1.0f);
        up = VectorScaleX(B_002DDF40.mat.row[0], scale.m_q);
    } else {
        up = g_2a2dc0;
    }
    MATRIX3Q built = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(flying->field_0x90, up);
    mat = built;
    FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(flying, flying->pos, &mat);
}
