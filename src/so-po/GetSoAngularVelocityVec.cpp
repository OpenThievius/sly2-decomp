// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "xf.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "vu0class.h"

extern "C" void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3Q *);
/* the rate of change of a transform relative to pxfEnd (0: the world) */
extern "C" MATRIX4 *GetXfChainRateMatrix(MATRIX4 *pmatOut, XF *pxfFirst, XF *pxfEnd);
extern "C" QW g_2a2dd0;

/* the rotation part of a transform matrix */
static inline const MATRIX3Q &RotationOf(const MATRIX4 &mat)
{
    return *(const MATRIX3Q *)&mat;
}

/* InvertMatrix3 with the inverse returned by value */
extern "C" MATRIX3Q InverseOf(const MATRIX3Q &mat) asm("InvertMatrix3");

/* the angular velocity of a dynamic object's angular transform, read off the skew part of its rate matrix taken out of the rotation */
extern "C" QW GetSoAngularVelocityVec(SO *pso)
{
    XF *pxf = pso->pxfAngular;
    if (pxf == 0 || pxf->dof != 6)
        return g_2a2dd0;
    MATRIX3Q mat;
    MATRIX3Q matRate;
    {
        MATRIX4 rate;
        GetXfChainRateMatrix(&rate, pxf, 0);
        matRate = RotationOf(rate);
    }
    mat = RotationOf(pxf->matWorld);
    NormalizeRotateMatrix3__FP7MATRIX3(&mat);
    matRate = TransformRows3(matRate, TransformRows3(InverseOf(RotationOf(pxf->matWorld)), mat));
    return VectorHolderFromFloats3(((const VECTOR *)&matRate.row[1])->z, ((const VECTOR *)&matRate.row[2])->x, ((const VECTOR *)&matRate.row[0])->y).m_q;
}
