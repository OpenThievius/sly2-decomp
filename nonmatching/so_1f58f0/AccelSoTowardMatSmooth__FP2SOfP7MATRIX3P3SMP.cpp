/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "slotso.h"
#include "xf.h"
#include "matrix3q.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
void ConvertXfMat(MATRIX3Q *, XF *, XF *, MATRIX3 *);
void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3Q *);
void MatMulMatTransMat(MATRIX3Q *, MATRIX3Q *, MATRIX3Q *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3Q *, float *, QW *);
float GLimitAbs__Fff(float, float);
}
extern "C" void AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(SO *so, float dt, MATRIX3 *matrix, SMP *smp)
{
    XF *angular = so->pxfAngular;
    float speed = smp->v.x;
    float acceleration = (speed - smp->v.y) / smp->v.z;
    float stoppingAngle = (speed * speed) / (2.0f * acceleration);
    float current = LaneX(SqrtX(SquaredLength(angular->vel)));
    if (speed < current) {
        float slow = ((speed - current) * 2.5f) / current;
        angular->accelQ = VectorAdd(angular->accelQ, VectorScaleX(angular->vel, VectorFromFloat(slow)));
    }
    MATRIX3Q local, normalized, error;
    ConvertXfMat(&local, 0, angular->pxfParent, matrix);
    normalized = local;
    NormalizeRotateMatrix3__FP7MATRIX3(&normalized);
    MatMulMatTransMat(&error, (MATRIX3Q *)&angular->mat, &normalized);
    float angle;
    QW normal;
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&error, &angle, &normal);
    float along = LaneX(DotProduct(angular->vel, normal));
    float remaining = angle - (along + GLimitAbs__Fff((angle / stoppingAngle) * speed, speed)) * (g_2dded0.dt * 0.5f);
    float amount = angle;
    if (remaining < stoppingAngle)
        amount = GLimitAbs__Fff((remaining / stoppingAngle) * speed, speed);
    QW desired = VectorScaleX(normal, VectorFromFloat(amount));
    QW predicted = ScaleAddX(angular->vel, angular->accelQ, VectorFromFloat(g_2dded0.dt));
    QW change = VectorSub(desired, predicted);
    float magnitude = LaneX(SqrtX(SquaredLength(change)));
    float limit = acceleration * g_2dded0.dt;
    float scale;
    if (magnitude < limit)
        scale = 1.0f / g_2dded0.dt;
    else
        scale = acceleration / magnitude;
    angular->accelQ = VectorAdd(angular->accelQ, VectorScaleX(change, VectorFromFloat(scale)));
}
