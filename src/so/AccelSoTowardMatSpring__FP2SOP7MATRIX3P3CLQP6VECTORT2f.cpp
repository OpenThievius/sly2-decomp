// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "xf.h"
#include "so.h"
#include "clq.h"
#include "rows3.h"
#include "clock.h"

extern "C" {
ROWS3 ConvertXfMat(int, XF *, ROWS3 *);
QW ConvertXfVec(int, XF *, QW);
void MatMulMatTransMat(ROWS3 *, XF *, ROWS3 *);
void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3 *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(ROWS3 *, float *, VECTOR *);

void AccelSoTowardMatSpring__FP2SOP7MATRIX3P3CLQP6VECTORT2f(SO *so, ROWS3 *target, CLQ *angular, QW velocity, CLQ *linear, float unused)
{
    XF *xf = so->pxfAngular;
    if (angular) {
        ROWS3 frame;
        ROWS3 copy;
        VECTOR axis;
        float angle;
        {
            ROWS3 matrix = ConvertXfMat(0, xf->pxfParent, target);
            frame = matrix;
            NormalizeRotateMatrix3__FP7MATRIX3((MATRIX3 *)&frame);
            MatMulMatTransMat(&matrix, xf, &frame);
            copy = matrix;
        }
        DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&copy, &angle, &axis);
        if (0.0001f < angle) {
            float strength = angular->g2 * angle * angle + angular->g1 * angle + angular->g0;
            xf->accelQ = ScaleAddX(xf->accelQ, *(QW *)&axis, VectorHolderFromFloat(strength).m_q);
        }
    }
    if (linear) {
        QW target_velocity = ConvertXfVec(0, xf->pxfParent, velocity);
        QW difference = VectorSub(target_velocity, xf->vel);
        float length = LaneX(SqrtX(SquaredLength(difference)));
        if (0.0001f < length) {
            float strength = linear->g2 * length + linear->g1 + linear->g0 / length;
            float limit = 1.0f / g_2dded0.dt;
            if (limit < strength)
                strength = limit;
            xf->accelQ = ScaleAddX(xf->accelQ, difference, VectorHolderFromFloat(strength).m_q);
        }
    }
}
}
