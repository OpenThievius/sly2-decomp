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

/* turns the solid object so that its angular transform has the world rotation `target` */
extern "C" void RotateSoToMat(SO *pso, const MATRIX3Q *target)
{
    if (pso->pxfAngular == 0)
        return;
    MATRIX3Q parent;
    XF *pxfParent = pso->pxfAngular->pxfParent;
    if (pxfParent != 0) {
        const MATRIX3Q *world = (const MATRIX3Q *)&pxfParent->matWorld;
        parent.row[0] = world->row[0];
        parent.row[1] = world->row[1];
        parent.row[2] = world->row[2];
        NormalizeRotateMatrix3__FP7MATRIX3((MATRIX3 *)&parent);
    } else {
        memset(&parent, 0, sizeof(parent));
        ((MATRIX3 *)&parent)->mat[2][2] = 1.0f;
        ((MATRIX3 *)&parent)->mat[1][1] = 1.0f;
        ((MATRIX3 *)&parent)->mat[0][0] = 1.0f;
    }
    /* the target seen from the parent's frame; product is a second copy of it, stored and never read */
    MATRIX3Q local;
    MATRIX3Q inverse;
    MATRIX3Q product;
    InvertMatrix3(&inverse, &parent);
    product.row[0] = local.row[0] = TransformVectorRowsFirst(target->row[0], inverse.row[0], inverse.row[1], inverse.row[2]);
    local.row[1] = product.row[1] = TransformVectorRowsFirst(target->row[1], inverse.row[0], inverse.row[1], inverse.row[2]);
    local.row[2] = product.row[2] = TransformVectorRowsFirst(target->row[2], inverse.row[0], inverse.row[1], inverse.row[2]);
    XF *pxf = pso->pxfAngular;
    *(MATRIX3Q *)&pxf->mat = local;
    pxf->mat.mat[0][3] = 0.0f;
    pxf->mat.mat[1][3] = 0.0f;
    pxf->mat.mat[2][3] = 0.0f;
    B_003DD490.generation++;
    pso->pxfAngular->generation = B_003DD490.generation;
    pso->UpdateXfWorldHierarchy();
    DiscardSoXps(pso);
    WakeXf(pso, pso->pxfAngular);
    func_001F3900(pso);
}
