/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "xf.h"
#include "so.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "vu0class.h"

extern "C" int FXfKindHasVelocity(int kind);
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3Q *);
extern "C" QW ConvertXfVec(XF *, XF *, QW);
extern "C" void WakeXf(SO *pso, XF *pxf);
extern "C" void MarkSoOxaDirty(SO *);
extern "C" void WakeSo(SO *);
extern "C" void SetAloRenderedHierarchy(SO *alo, s64 hidden);

/* the rotation part of a transform matrix */
static inline const MATRIX3Q &RotationOf(const MATRIX4 &mat)
{
    return *(const MATRIX3Q *)&mat;
}

/* InvertMatrix3 with the inverse returned by value */
extern "C" MATRIX3Q InverseOf(const MATRIX3Q &mat) asm("InvertMatrix3");

/* gives a dynamic object's angular transform the velocity that makes the object turn at `velocity`, less what it already inherits; the
   difference is taken through the skew the world matrix has over its normalized rotation */
extern "C" void SetSoAngularVelocityVec(SO *pso, QW velocity)
{
    XF *pxf = pso->pxfAngular;
    if (pxf && pxf->dof == 6) {
        if (!FXfKindHasVelocity(pxf->kind))
            SetXfKind(pso, pxf, 1);
        int *vel = (int *)&pxf->vel;
        vel[2] = 0;
        vel[1] = 0;
        vel[0] = 0;
        const QW &velocityBase = pso->Slot34();
        MATRIX3Q mat = RotationOf(pxf->matWorld);
        NormalizeRotateMatrix3__FP7MATRIX3(&mat);
        MATRIX3Q matSkew = TransformRows3(InverseOf(mat), RotationOf(pxf->matWorld));
        pxf->vel = ConvertXfVec(0, pxf->pxfParent, TransformVector(VectorSubByReference(velocity, velocityBase), matSkew.row[0], matSkew.row[1], matSkew.row[2]));
        WakeXf(pso, pxf);
        MarkSoOxaDirty(pso);
        WakeSo(pso);
        SetAloRenderedHierarchy(pso, 0);
    }
}
