// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorquad.h"
#include "ripkinds.h"
#include "alo.h"

extern "C" {
s128 PosLoWorld(LO *plo);
MATRIX4 *PmatLoWorld(LO *plo);
void PredictXfTransform(void *pxfFirst, void *pxfLast, float dt, float *pmat, float *pmatRate);
MATRIX3Q MatMulMatTransMat(QW *, MATRIX3Q *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3 *pmat, float *prad, VECTOR *pnormal);
}

/* Takes the pose of the source object, works out the velocity and the turn (with a whole extra one) that bring the effect to where its
   target will be at the end of its life, and removes the source from the world. */
void LaunchMatch__FP5MATCH(MATCH *effect)
{
    QW targetFrame[4];
    MATRIX3Q turn;
    VECTORQUAD scale;

    effect->pos = PosLoWorld(effect->source);
    effect->rotation = *(MATRIX3Q *)PmatLoWorld(effect->source);
    PredictXfTransform(effect->palo->pxfRoot, 0, effect->dtLifetime, (float *)targetFrame, 0);

    float perSecond = 1.0f / effect->dtLifetime;
    float negativeHalfLife = effect->dtLifetime * -0.5f;
    QW delta = VectorSub(targetFrame[3], effect->pos);
    scale.q = VectorFromFloat(perSecond);
    QW deltaScale = scale.q;
    scale.q = VectorFromFloat(negativeHalfLife);
    effect->velocity = BlendX(deltaScale, delta, scale.q, effect->acceleration);

    MATRIX3Q turnProduct = MatMulMatTransMat(targetFrame, &effect->rotation);
    turn = turnProduct;
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR((MATRIX3 *)&turn, &effect->turnAngle, (VECTOR *)&effect->turnAxis);

    float angle = effect->turnAngle;
    if (angle > 0.0f)
        effect->turnAngle = angle + 6.2831855f;
    else
        effect->turnAngle = angle - 6.2831855f;

    effect->source->Remove();
    effect->source = 0;
}
