// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "xf.h"
#include "so.h"
#include "rows3.h"
#include "clock.h"
#include "vectorquad.h"
#include "smp.h"

void NormalizeRotateMatrix3(MATRIX3 *);
void DecomposeRotateMatrixRad(MATRIX3 *, float *, VECTOR *);
float GLimitAbs(float, float);

extern "C" {
MATRIX3 *ConvertXfMat(MATRIX3 *pmatConverted, XF *pxfFrom, XF *pxfTo, const MATRIX3Q *pmat);
ROWS3 MatMulMatTransMat(XF *, ROWS3 *);

// Angular acceleration toward the rotation `target`: the speed limit is psmp->svFast, the braking rate (svFast - svSlow) / dtFast.
void AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(SO *pso, ROWS3 *target, SMP *psmp)
{
    ROWS3 matTarget;
    ROWS3 matError;
    VECTOR vecAxis;
    VECTOR velocityWanted;
    VECTOR dv;
    VECTOR velocity;
    XF *pxf = pso->pxfAngular;
    float speedMax = psmp->svFast;
    float rate = (speedMax - psmp->svSlow) / psmp->dtFast;
    float radBrake = speedMax * speedMax / (2.0f * rate);
    float speed = LaneX(SqrtX(SquaredLength(pxf->vel)));
    if (speedMax < speed) {
        VECTORQUAD scaleBrake;
        scaleBrake.q = VectorFromFloat((speedMax - speed) * 2.5f / speed);
        *(QW *)&dv = VectorScaleX(pxf->vel, scaleBrake.q);
        pxf->accelQ = VectorAdd(pxf->accelQ, *(QW *)&dv);
    }
    {
        ROWS3 converted;
        ConvertXfMat((MATRIX3 *)&converted, 0, pxf->pxfParent, (const MATRIX3Q *)target);
        matTarget = converted;
    }
    NormalizeRotateMatrix3((MATRIX3 *)&matTarget);
    matError = MatMulMatTransMat(pxf, &matTarget);
    float angle;
    DecomposeRotateMatrixRad((MATRIX3 *)&matError, &angle, &vecAxis);
    float speedWanted = GLimitAbs(angle / radBrake * speedMax, speedMax);
    float dtHalf = g_2dded0.dt * 0.5f;
    speed = LaneX(DotProduct(pxf->vel, *(QW *)&vecAxis));
    float anglePredicted = angle - (speed + speedWanted) * dtHalf;
    if (anglePredicted < radBrake)
        speedWanted = GLimitAbs(anglePredicted / radBrake * speedMax, speedMax);
    {
        VECTORQUAD scaleWanted;
        scaleWanted.q = VectorFromFloat(speedWanted);
        *(QW *)&velocityWanted = VectorScaleX(*(QW *)&vecAxis, scaleWanted.q);
    }
    QW velocityNow = pxf->vel;
    {
        VECTORQUAD frameTime;
        frameTime.q = VectorFromFloat(g_2dded0.dt);
        *(QW *)&velocity = ScaleAddX(velocityNow, pxf->accelQ, frameTime.q);
    }
    *(QW *)&dv = VectorSub(*(QW *)&velocityWanted, *(QW *)&velocity);
    float length = LaneX(SqrtX(SquaredLength(*(QW *)&dv)));
    if (length < rate * g_2dded0.dt) {
        VECTORQUAD scale;
        scale.q = VectorFromFloat(1.0f / g_2dded0.dt);
        *(QW *)&dv = VectorScaleX(*(QW *)&dv, scale.q);
    } else {
        VECTORQUAD scale;
        scale.q = VectorFromFloat(rate / length);
        *(QW *)&dv = VectorScaleX(*(QW *)&dv, scale.q);
    }
    pxf->accelQ = VectorAdd(pxf->accelQ, *(QW *)&dv);
}
}
