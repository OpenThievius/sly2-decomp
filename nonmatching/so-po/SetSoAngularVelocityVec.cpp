// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "so.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" int FXfKindHasVelocity(short);
extern "C" void SetXfKind(SO *, XF *, int);
extern "C" void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3Q *);
extern "C" QW ConvertXfVec(XF *, XF *, QW);
extern "C" void WakeXf(SO *, XF *);
extern "C" void func_001F4BF8(SO *);
extern "C" void func_001F5078(SO *);
extern "C" void func_001F8668(SO *, int);

extern "C" void SetSoAngularVelocityVec(SO *so, QW velocity)
{
    XF *xf = so->pxfAngular;
    if (xf && xf->dof == 6) {
        if (!FXfKindHasVelocity(xf->kind))
            SetXfKind(so, xf, 1);
        s32 *vel = (s32 *)&xf->vel;
        vel[2] = 0;
        vel[1] = 0;
        vel[0] = 0;
        QW base = so->Slot34();
        const MATRIX3Q *world = (const MATRIX3Q *)&xf->matWorld;
        MATRIX3Q rotation = *world;
        MATRIX3Q inverse;
        NormalizeRotateMatrix3__FP7MATRIX3(&rotation);
        InvertMatrix3(&inverse, &rotation);
        QW delta = VectorSub(velocity, base);
        MATRIX3Q transform;
        transform.row[0] = TransformVector(inverse.row[0], world->row[0], world->row[1], world->row[2]);
        transform.row[1] = TransformVector(inverse.row[1], world->row[0], world->row[1], world->row[2]);
        transform.row[2] = TransformVector(inverse.row[2], world->row[0], world->row[1], world->row[2]);
        QW local = TransformVector(delta, transform.row[0], transform.row[1], transform.row[2]);
        xf->vel = ConvertXfVec(0, xf->pxfParent, local);
        WakeXf(so, xf);
        func_001F4BF8(so);
        func_001F5078(so);
        func_001F8668(so, 0);
    }
}
