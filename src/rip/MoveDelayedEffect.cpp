// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ripkinds.h"
#include "alo.h"

extern "C" {
void PredictXfTransform(void *pxfFirst, void *pxfLast, float dt, float *pmat, float *pmatRate);
void EvaluateBezierPos__FfffP6VECTORN63(float dtTotal, float dtElapsed, float timeScale, QW pos0, QW velocity0, QW pos1, QW velocity1, QW *pos, QW *velocity, QW *acceleration);
MATRIX3Q LoadRotateMatrixRad(QW, float);
}

/* the rows of mat each rotated by the three rows of rotation, into out */
static inline void RotateMatrix3(MATRIX3Q *out, const MATRIX3Q &rotation, const MATRIX3Q &mat)
{
    MATRIX3Q result;
    result.row[0] = TransformVectorRowsFirst(mat.row[0], rotation.row[0], rotation.row[1], rotation.row[2]);
    out->row[0] = result.row[0];
    result.row[1] = TransformVectorRowsFirst(mat.row[1], rotation.row[0], rotation.row[1], rotation.row[2]);
    out->row[1] = result.row[1];
    result.row[2] = TransformVectorRowsFirst(mat.row[2], rotation.row[0], rotation.row[1], rotation.row[2]);
    out->row[2] = result.row[2];
}

/* Moves a started effect towards where its target will be at the end of its life, turning it so that it arrives in the target's pose. */
extern "C" void MoveDelayedEffect(MATCH *effect)
{
    if (g_2dded0.t < effect->tStart)
        return;

    QW targetFrame[4];
    MATRIX3Q rotation;
    effect->posPrev = effect->pos;
    float lifeLeft = g_2dded0.dt >? (effect->tStart + effect->dtLifetime - g_2dded0.t);
    PredictXfTransform(effect->palo->pxfRoot, 0, lifeLeft, (float *)targetFrame, 0);
    QW velocity = effect->velocity;
    QW velocityEnd = BlendThreeX(VectorHolderFromFloat(1.5f / lifeLeft).m_q, VectorSub(targetFrame[3], effect->pos),
                            VectorHolderFromFloat(-0.5f).m_q, velocity,
                            VectorHolderFromFloat(0.25f).m_q, VectorScaleX(effect->acceleration, VectorHolderFromFloat(lifeLeft).m_q));
    EvaluateBezierPos__FfffP6VECTORN63(lifeLeft, g_2dded0.dt, 1.0f, effect->pos, velocity, targetFrame[3], velocityEnd, &effect->pos, &effect->velocity, 0);
    rotation = LoadRotateMatrixRad(effect->turnAxis, effect->turnAngle * lifeLeft / effect->dtLifetime);
    MATRIX3Q turned;
    RotateMatrix3(&turned, rotation, *(MATRIX3Q *)targetFrame);
    effect->rotation = turned;
}
