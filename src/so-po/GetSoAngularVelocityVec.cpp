// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "xf.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "vu0class.h"

extern "C" void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3Q *);
/* the rate of change of a transform relative to pxfEnd (0: the world); the matrix comes back through the hidden pointer (fun_0022d148.cpp) */
extern "C" MATRIX4 func_0022D148(XF *, XF *);
extern "C" QW g_2a2dd0;

/* the rotation part of a transform matrix */
static inline const MATRIX3Q &RotationOf(const MATRIX4 &mat)
{
    return *(const MATRIX3Q *)&mat;
}

/* InvertMatrix3 (0x11B340) as retail's code has it: it returns its hidden result pointer ($v0 = $a0), so the matrix comes back by value */
extern "C" MATRIX3Q InverseOf(const MATRIX3Q &mat) asm("InvertMatrix3");

/* the angular velocity of a dynamic object's angular transform, read off the skew part of its rate matrix taken out of the rotation */
extern "C" QW GetSoAngularVelocityVec(SO *pso)
{
    XF *pxf = pso->pxfAngular;
    if (pxf == 0 || pxf->dof != 6)
        return g_2a2dd0;
    MATRIX3Q mat;
    MATRIX3Q matRate;
    matRate = RotationOf(func_0022D148(pxf, 0));
    mat = RotationOf(pxf->matWorld);
    NormalizeRotateMatrix3__FP7MATRIX3(&mat);
    matRate = TransformRows3(matRate, TransformRows3(InverseOf(RotationOf(pxf->matWorld)), mat));
    return VectorHolderFromFloats3(((const VECTOR *)&matRate.row[1])->z, ((const VECTOR *)&matRate.row[2])->x, ((const VECTOR *)&matRate.row[0])->y).m_q;
}
