// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "matrix3q.h"
#include "vu0inline.h"

struct XFO { u8 unknown_0x0[0x60]; void *xf; };
struct MATCH {
    u8 unknown_0x0[0x14]; float tStart; float t; XFO *pxfo; u8 unknown_0x20[0x20];
    MATRIX3Q mat; QW pos; QW posPrev; QW vel; QW rel; u8 unknown_0xB0[0x40];
    QW normal; float rad;
};

extern "C" {
void PredictXfTransform(void *, void *, float, QW *, void *);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, void *);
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

extern "C" void ProjectMatchTransform__FP5MATCHf(MATCH *match)
{
    if (g_2dded0.t < match->tStart)
        return;

    QW frame[4];
    MATRIX3Q rotation;
    match->posPrev = match->pos;
    float dt = g_2dded0.dt >? (match->tStart + match->t - g_2dded0.t);
    PredictXfTransform(match->pxfo->xf, 0, dt, frame, 0);
    QW velocity = match->vel;
    QW target = BlendThreeX(VectorHolderFromFloat(1.5f / dt).m_q, VectorSub(frame[3], match->pos),
                            VectorHolderFromFloat(-0.5f).m_q, velocity,
                            VectorHolderFromFloat(0.25f).m_q, VectorScaleX(match->rel, VectorHolderFromFloat(dt).m_q));
    EvaluateBezierPos__FfffP6VECTORN63(dt, g_2dded0.dt, 1.0f, match->pos, velocity, frame[3], target, &match->pos, &match->vel, 0);
    rotation = LoadRotateMatrixRad(match->normal, match->rad * dt / match->t);
    MATRIX3Q product;
    RotateMatrix3(&product, rotation, *(MATRIX3Q *)frame);
    match->mat = product;
}
