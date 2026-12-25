// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "sly2.h"
#include "rip.h"
#include "matrix3q.h"
#include "cm.h"
extern "C" QW g_2a2dc0; /* the world's up */
extern CM B_002DDF40;
extern "C" int FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(RIP *, QW, MATRIX3Q *);
extern "C" MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);

/* a projectile effect: what its emitter gave it follows the RIP (PostFlyingEmit) */
struct FLYING : RIP {
    /* 0xF0 */ s32 hitMarkObject;
    /* 0xF4 */ s32 facesCamera;
};

/* Draws the effect along its velocity, its up towards the camera when it faces it. */
void RenderFlying__FP6FLYINGP2CM(FLYING *effect)
{
    MATRIX3Q rotation;
    QW up;
    if (effect->facesCamera != 0) {
        VectorHolder scale = VectorHolderFromFloat(-1.0f);
        up = VectorScaleX(B_002DDF40.mat.row[0], scale.m_q);
    } else {
        up = g_2a2dc0;
    }
    MATRIX3Q built = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(effect->field_0x90, up);
    rotation = built;
    FRenderRipPosMat__FP3RIPP2CMP6VECTORP7MATRIX3(effect, effect->pos, &rotation);
}
