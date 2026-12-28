// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "xf.h"
#include "so.h"
#include "clq.h"
#include "rows3.h"
#include "clock.h"

#define SPRING_ERROR_MIN 0.0001f // a smaller error is left alone

void NormalizeRotateMatrix3(MATRIX3 *);
void DecomposeRotateMatrixRad(MATRIX3 *, float *, VECTOR *);

extern "C" {
MATRIX3 *ConvertXfMat(MATRIX3 *pmatConverted, XF *pxfFrom, XF *pxfTo, const MATRIX3Q *pmat);
QW ConvertXfVec(XF *pxfFrom, XF *pxfTo, QW vec);
void MatMulMatTransMat(ROWS3 *, XF *, ROWS3 *);

void AccelSoTowardMatSpring__FP2SOP7MATRIX3P3CLQP6VECTORT2f(SO *pso, ROWS3 *target, CLQ *pclqAngular, QW vTarget, CLQ *pclqLinear)
{
    XF *pxf = pso->pxfAngular;
    if (pclqAngular) {
        ROWS3 matTarget;
        ROWS3 matError;
        VECTOR vecAxis;
        float angle;
        {
            ROWS3 matrix;
            ConvertXfMat((MATRIX3 *)&matrix, 0, pxf->pxfParent, (const MATRIX3Q *)target);
            matTarget = matrix;
            NormalizeRotateMatrix3((MATRIX3 *)&matTarget);
            MatMulMatTransMat(&matrix, pxf, &matTarget);
            matError = matrix;
        }
        DecomposeRotateMatrixRad((MATRIX3 *)&matError, &angle, &vecAxis);
        if (angle > SPRING_ERROR_MIN) {
            float gain = pclqAngular->g2 * angle * angle + pclqAngular->g1 * angle + pclqAngular->g0;
            pxf->accelQ = ScaleAddX(pxf->accelQ, *(QW *)&vecAxis, VectorHolderFromFloat(gain).m_q);
        }
    }
    if (pclqLinear) {
        QW velocityTarget = ConvertXfVec(0, pxf->pxfParent, vTarget);
        QW dv = VectorSub(velocityTarget, pxf->vel);
        float length = LaneX(SqrtX(SquaredLength(dv)));
        if (length > SPRING_ERROR_MIN) {
            float gain = pclqLinear->g2 * length + pclqLinear->g1 + pclqLinear->g0 / length;
            float limit = 1.0f / g_2dded0.dt;
            if (limit < gain)
                gain = limit;
            pxf->accelQ = ScaleAddX(pxf->accelQ, dv, VectorHolderFromFloat(gain).m_q);
        }
    }
}
}
