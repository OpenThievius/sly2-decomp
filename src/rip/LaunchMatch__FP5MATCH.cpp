// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* the object the effect moves to: the transform it is drawn with */
struct MATCHTARGET { u8 unknown_0x0[0x60]; void *transform; };

/* a delayed effect: rip.h's RIP and its own words from 0xF0 */
struct MATCH {
    u8 unknown_0x0[0x18];
    /* 0x18 */ float lifetime;
    /* 0x1C */ MATCHTARGET *target;
    u8 unknown_0x20[0x20];
    /* 0x40 */ MATRIX3Q rotation;
    /* 0x70 */ QW pos;
    u8 unknown_0x80[0x10];
    /* 0x90 */ QW velocity;
    /* 0xA0 */ QW acceleration;
    u8 unknown_0xB0[0x40];
    /* 0xF0 */ QW turnAxis;
    /* 0x100 */ float turnAngle; /* how far it turns about turnAxis over its life */
    /* 0x104 */ LO *source;      /* the object whose pose it takes */
};
union VU_SCALE { QW q; VECTOR v; };

extern "C" {
QW PosLoWorld(LO *);
MATRIX3Q *PmatLoWorld(LO *);
void PredictXfTransform(void *, void *, float, QW *, void *);
MATRIX3Q MatMulMatTransMat(QW *, MATRIX3Q *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3Q *, float *, QW *);
}

/* Takes the pose of the source object, works out the velocity and the turn (with a whole extra one) that bring the effect to where its
   target will be at the end of its life, and removes the source from the world. */
void LaunchMatch__FP5MATCH(MATCH *effect)
{
    QW targetFrame[4];
    MATRIX3Q turn;
    VU_SCALE scale;

    effect->pos = PosLoWorld(effect->source);
    effect->rotation = *PmatLoWorld(effect->source);
    PredictXfTransform(effect->target->transform, 0, effect->lifetime, targetFrame, 0);

    float perSecond = 1.0f / effect->lifetime;
    float negativeHalfLife = effect->lifetime * -0.5f;
    QW delta = VectorSub(targetFrame[3], effect->pos);
    scale.q = VectorFromFloat(perSecond);
    QW deltaScale = scale.q;
    scale.q = VectorFromFloat(negativeHalfLife);
    effect->velocity = BlendX(deltaScale, delta, scale.q, effect->acceleration);

    MATRIX3Q turnProduct = MatMulMatTransMat(targetFrame, &effect->rotation);
    turn = turnProduct;
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&turn, &effect->turnAngle, &effect->turnAxis);

    float angle = effect->turnAngle;
    if (0.0f < angle)
        effect->turnAngle = angle + 6.2831855f;
    else
        effect->turnAngle = angle - 6.2831855f;

    effect->source->Remove();
    effect->source = 0;
}
