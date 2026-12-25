// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "matrix3q.h"
#include "vu0inline.h"

/* the object the effect moves to: the transform it is drawn with */
struct MATCHTARGET { u8 unknown_0x0[0x60]; void *transform; };

/* a delayed effect: rip.h's RIP and its own words from 0xF0 (LaunchMatch) */
struct MATCH {
    u8 unknown_0x0[0x14];
    /* 0x14 */ float start;
    /* 0x18 */ float lifetime;
    /* 0x1C */ MATCHTARGET *target;
    u8 unknown_0x20[0x20];
    /* 0x40 */ MATRIX3Q rotation;
    /* 0x70 */ QW pos;
    /* 0x80 */ QW posPrev;
    /* 0x90 */ QW velocity;
    /* 0xA0 */ QW acceleration;
    u8 unknown_0xB0[0x40];
    /* 0xF0 */ QW turnAxis;
    /* 0x100 */ float turnAngle; /* how far it turns about turnAxis over its life */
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

/* Moves a started effect towards where its target will be at the end of its life, turning it so that it arrives in the target's pose. */
extern "C" void ProjectMatchTransform__FP5MATCHf(MATCH *effect)
{
    if (g_2dded0.t < effect->start)
        return;

    QW targetFrame[4];
    MATRIX3Q rotation;
    effect->posPrev = effect->pos;
    float lifeLeft = g_2dded0.dt >? (effect->start + effect->lifetime - g_2dded0.t);
    PredictXfTransform(effect->target->transform, 0, lifeLeft, targetFrame, 0);
    QW velocity = effect->velocity;
    QW velocityEnd = BlendThreeX(VectorHolderFromFloat(1.5f / lifeLeft).m_q, VectorSub(targetFrame[3], effect->pos),
                            VectorHolderFromFloat(-0.5f).m_q, velocity,
                            VectorHolderFromFloat(0.25f).m_q, VectorScaleX(effect->acceleration, VectorHolderFromFloat(lifeLeft).m_q));
    EvaluateBezierPos__FfffP6VECTORN63(lifeLeft, g_2dded0.dt, 1.0f, effect->pos, velocity, targetFrame[3], velocityEnd, &effect->pos, &effect->velocity, 0);
    rotation = LoadRotateMatrixRad(effect->turnAxis, effect->turnAngle * lifeLeft / effect->lifetime);
    MATRIX3Q turned;
    RotateMatrix3(&turned, rotation, *(MATRIX3Q *)targetFrame);
    effect->rotation = turned;
}
