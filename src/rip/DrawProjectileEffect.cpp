// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "sly2.h"
#include "rip.h"
#include "matrix3q.h"
#include "cm.h"
#include "ripkinds.h"
extern "C" QW g_2a2dc0; /* the world's up */
extern CM B_002DDF40;
int DrawEffectAt(RIP *effect, QW pos, MATRIX3Q *rotation);
extern "C" MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);

/* Draws the effect along its velocity, its up towards the camera when it faces it. */
extern "C" void DrawProjectileEffect(FLYING *effect)
{
    MATRIX3Q rotation;
    QW up;
    if (effect->facesCamera != 0) {
        up = VectorScaleX(B_002DDF40.mat.row[0], VectorHolderFromFloat(-1.0f).m_q);
    } else {
        up = g_2a2dc0;
    }
    rotation = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(effect->velocity, up);
    DrawEffectAt(effect, effect->pos, &rotation);
}
