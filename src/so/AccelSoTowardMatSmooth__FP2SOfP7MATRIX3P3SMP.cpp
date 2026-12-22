// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "xf.h"
#include "so.h"
#include "rows3.h"
#include "clock.h"

/* a smoothing block: the fast speed, the slow speed and the time between them */
struct SMP {
    f32 svFast, svSlow, dtFast;
};

union VU_SCALE { QW q; VECTOR v; };
extern "C" {
ROWS3 ConvertXfMat(int, XF *, ROWS3 *);
ROWS3 MatMulMatTransMat(XF *, ROWS3 *);
void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3 *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(ROWS3 *, float *, VECTOR *);
float GLimitAbs__Fff(float, float);

// Angular acceleration toward the rotation `target`: the speed limit is psmp->svFast, the braking rate (svFast - svSlow) / dtFast.
void AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(SO *so, ROWS3 *target, SMP *psmp)
{
    ROWS3 frame;
    ROWS3 copy;
    VECTOR axis;
    VECTOR velocityWanted;
    VECTOR dv;
    VECTOR velocity;
    XF *xf = so->pxfAngular;
    float speedMax = psmp->svFast;
    float rate = (speedMax - psmp->svSlow) / psmp->dtFast;
    float radBrake = speedMax * speedMax / (2.0f * rate);
    float speed = LaneX(SqrtX(SquaredLength(xf->vel)));
    if (speedMax < speed) {
        VU_SCALE scaleBrake;
        scaleBrake.q = VectorFromFloat((speedMax - speed) * 2.5f / speed);
        *(QW *)&dv = VectorScaleX(xf->vel, scaleBrake.q);
        xf->accelQ = VectorAdd(xf->accelQ, *(QW *)&dv);
    }
    frame = ConvertXfMat(0, xf->pxfParent, target);
    NormalizeRotateMatrix3__FP7MATRIX3((MATRIX3 *)&frame);
    copy = MatMulMatTransMat(xf, &frame);
    float angle;
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&copy, &angle, &axis);
    float speedWanted = GLimitAbs__Fff(angle / radBrake * speedMax, speedMax);
    float dtHalf = g_2dded0.dt * 0.5f;
    speed = LaneX(DotProduct(xf->vel, *(QW *)&axis));
    float anglePredicted = angle - (speed + speedWanted) * dtHalf;
    if (anglePredicted < radBrake)
        speedWanted = GLimitAbs__Fff(anglePredicted / radBrake * speedMax, speedMax);
    {
        VU_SCALE scaleWanted;
        scaleWanted.q = VectorFromFloat(speedWanted);
        *(QW *)&velocityWanted = VectorScaleX(*(QW *)&axis, scaleWanted.q);
    }
    QW velocityNow = xf->vel;
    {
        VU_SCALE frameTime;
        frameTime.q = VectorFromFloat(g_2dded0.dt);
        *(QW *)&velocity = ScaleAddX(velocityNow, xf->accelQ, frameTime.q);
    }
    *(QW *)&dv = VectorSub(*(QW *)&velocityWanted, *(QW *)&velocity);
    float length = LaneX(SqrtX(SquaredLength(*(QW *)&dv)));
    if (length < rate * g_2dded0.dt) {
        VU_SCALE scale;
        scale.q = VectorFromFloat(1.0f / g_2dded0.dt);
        *(QW *)&dv = VectorScaleX(*(QW *)&dv, scale.q);
    } else {
        VU_SCALE scale;
        scale.q = VectorFromFloat(rate / length);
        *(QW *)&dv = VectorScaleX(*(QW *)&dv, scale.q);
    }
    xf->accelQ = VectorAdd(xf->accelQ, *(QW *)&dv);
}
}
