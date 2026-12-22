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

/* turns the solid object so that its angular transform has the world rotation `target` */
extern "C" void RotateSoToMat(SO *so, const MATRIX3Q *target)
{
    if (so->pxfAngular == 0)
        return;
    MATRIX3Q parent;
    XF *pxfParent = so->pxfAngular->pxfParent;
    if (pxfParent != 0) {
        const MATRIX3Q *world = (const MATRIX3Q *)&pxfParent->matWorld;
        parent.row[0] = world->row[0];
        parent.row[1] = world->row[1];
        parent.row[2] = world->row[2];
        NormalizeRotateMatrix3__FP7MATRIX3((MATRIX3 *)&parent);
    } else {
        memset(&parent, 0, sizeof(parent));
        ((float *)&parent)[10] = 1.0f;
        ((float *)&parent)[5] = 1.0f;
        ((float *)&parent)[0] = 1.0f;
    }
    /* the target seen from the parent's frame: product is a second copy that retail also stores (as in UpdateXfMirror) */
    MATRIX3Q local;
    MATRIX3Q inverse;
    MATRIX3Q product;
    InvertMatrix3(&inverse, &parent);
    product.row[0] = local.row[0] = TransformVectorRowsFirst(target->row[0], inverse.row[0], inverse.row[1], inverse.row[2]);
    local.row[1] = product.row[1] = TransformVectorRowsFirst(target->row[1], inverse.row[0], inverse.row[1], inverse.row[2]);
    local.row[2] = product.row[2] = TransformVectorRowsFirst(target->row[2], inverse.row[0], inverse.row[1], inverse.row[2]);
    XF *xf = so->pxfAngular;
    *(MATRIX3Q *)&xf->mat = local;
    xf->mat.mat[0][3] = 0.0f;
    xf->mat.mat[1][3] = 0.0f;
    xf->mat.mat[2][3] = 0.0f;
    B_003DD490.generation++;
    so->pxfAngular->generation = B_003DD490.generation;
    so->UpdateXfWorldHierarchy();
    DiscardSoXps(so);
    WakeXf(so, so->pxfAngular);
    func_001F3900(so);
}
