// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "xf.h"
#include "sw.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern SW B_003DD490;
extern "C" void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3 *);
extern "C" void DiscardSoXps(SO *);
extern "C" void WakeXf(SO *, XF *);
extern "C" void func_001F3900(SO *);

extern "C" void RotateSoToMat(SO *so, const MATRIX3Q *target)
{
    XF *xf = so->pxfAngular;
    if (xf == 0)
        return;
    MATRIX3Q parent;
    if (xf->pxfParent != 0) {
        parent.row[0] = xf->pxfParent->matWorld.row[0];
        parent.row[1] = xf->pxfParent->matWorld.row[1];
        parent.row[2] = xf->pxfParent->matWorld.row[2];
        NormalizeRotateMatrix3__FP7MATRIX3((MATRIX3 *)&parent);
    } else {
        memset(&parent, 0, sizeof(parent));
        ((float *)&parent)[0] = 1.0f;
        ((float *)&parent)[5] = 1.0f;
        ((float *)&parent)[10] = 1.0f;
    }
    MATRIX3Q inverse;
    InvertMatrix3(&inverse, &parent);
    xf->mat.row[0] = TransformVectorRowsFirst(target->row[0], inverse.row[0], inverse.row[1], inverse.row[2]);
    xf->mat.row[1] = TransformVectorRowsFirst(target->row[1], inverse.row[0], inverse.row[1], inverse.row[2]);
    xf->mat.row[2] = TransformVectorRowsFirst(target->row[2], inverse.row[0], inverse.row[1], inverse.row[2]);
    ((float *)&xf->mat)[3] = 0.0f;
    ((float *)&xf->mat)[7] = 0.0f;
    ((float *)&xf->mat)[11] = 0.0f;
    xf->generation = ++B_003DD490.generation;
    so->UpdateXfWorldHierarchy();
    DiscardSoXps(so);
    WakeXf(so, so->pxfAngular);
    func_001F3900(so);
}
