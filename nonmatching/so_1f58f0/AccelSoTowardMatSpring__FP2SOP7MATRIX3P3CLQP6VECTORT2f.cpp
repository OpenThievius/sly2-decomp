// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
#include "xf.h"
#include "clq.h"
#include "matrix3q.h"
#include "rows3.h"
#include "vu0inline.h"
extern "C" {
ROWS3 ConvertXfMat(int, XF *, ROWS3 *);
void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3Q *);
void MatMulMatTransMat(MATRIX3Q *, const MATRIX3Q *, const MATRIX3Q *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3Q *, float *, VECTOR *);
QW ConvertXfVec(XF *, XF *, QW);
extern float g_2dded4;
}
extern "C" void AccelSoTowardMatSpring__FP2SOP7MATRIX3P3CLQP6VECTORT2f(
    SO *so, MATRIX3Q *goal, CLQ *angular, QW velocity, CLQ *linear)
{
    XF *xf = so->pxfAngular;
    if (angular != 0) {
        ROWS3 converted = ConvertXfMat(0, xf->pxfParent, (ROWS3 *)goal);
        MATRIX3Q rotation = *(MATRIX3Q *)&converted;
        MATRIX3Q difference;
        NormalizeRotateMatrix3__FP7MATRIX3(&rotation);
        MatMulMatTransMat(&difference, (const MATRIX3Q *)xf, &rotation);
        float angle;
        VECTOR axis;
        DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&difference, &angle, &axis);
        if (angle > 0.0001f) {
            float scale = angular->g2 * angle * angle + angular->g1 * angle + angular->g0;
            xf->accelQ = ScaleAddX(xf->accelQ, *(QW *)&axis, VectorFromFloat(scale));
        }
    }
    if (linear != 0) {
        QW goalVelocity = ConvertXfVec(0, xf->pxfParent, velocity);
        QW delta = VectorSub(goalVelocity, xf->vel);
        float speed = LaneXMoved(SqrtX(SquaredLength(delta)));
        if (speed > 0.0001f) {
            float scale = linear->g2 * speed + linear->g1 + linear->g0 / speed;
            float limit = 1.0f / g_2dded4;
            if (scale > limit)
                scale = limit;
            xf->accelQ = ScaleAddX(xf->accelQ, delta, VectorFromFloat(scale));
        }
    }
}
