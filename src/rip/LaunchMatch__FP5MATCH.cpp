// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct M3_1CFD30 { QW r0; QW r1; QW r2; };
struct XFO1CFD30 { u8 unknown_0x0[0x60]; void *xf; };
struct MATCH {
    u8 unknown_0x0[0x18]; float t; XFO1CFD30 *pxfo; u8 unknown_0x20[0x20];
    M3_1CFD30 mat; QW pos; u8 unknown_0x80[0x10]; QW vel; QW rel; u8 unknown_0xB0[0x40];
    QW normal; float rad; LO *plo;
};
union VU_SCALE { QW q; VECTOR v; };

extern "C" {
QW PosLoWorld(LO *);
M3_1CFD30 *PmatLoWorld(LO *);
void PredictXfTransform(void *, void *, float, QW *, void *);
void MatMulMatTransMat(M3_1CFD30 *, QW *, M3_1CFD30 *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(M3_1CFD30 *, float *, QW *);
}

void LaunchMatch__FP5MATCH(MATCH *match)
{
    QW frame[4];
    M3_1CFD30 local;
    VU_SCALE scale;
    M3_1CFD30 product;

    match->pos = PosLoWorld(match->plo);
    match->mat = *PmatLoWorld(match->plo);
    PredictXfTransform(match->pxfo->xf, 0, match->t, frame, 0);

    float inverse = 1.0f / match->t;
    float negativeHalf = match->t * -0.5f;
    QW delta = VectorSub(frame[3], match->pos);
    scale.q = VectorFromFloat(inverse);
    QW first = scale.q;
    scale.q = VectorFromFloat(negativeHalf);
    match->vel = BlendX(first, delta, scale.q, match->rel);

    MatMulMatTransMat(&product, frame, &match->mat);
    local = product;
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&local, &match->rad, &match->normal);

    float rad = match->rad;
    if (0.0f < rad)
        match->rad = rad + 6.2831855f;
    else
        match->rad = rad - 6.2831855f;

    match->plo->Remove();
    match->plo = 0;
}
