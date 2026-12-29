// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "step.h"
#include "geom.h"
extern "C" {
void InvertMatrix4Affine(MATRIX4 *, const MATRIX4 *);
void __ml__FRC7MATRIX4T0(MATRIX4 *, const MATRIX4 &, const MATRIX4 &);
struct SO;
void MarkSoOxaDirty(SO *pso);
}
extern "C" void SetStepHullPart(STEP *pstep, GEOM *pgeomSource, int fRecompute)
{
    pstep->field_0x25C = pgeomSource;
    if (fRecompute != 0) {
        struct { MATRIX4 copy; MATRIX4 product; MATRIX4 inverse; } matrices;
        MATRIX4 *pinverse = &matrices.inverse;
        MATRIX4 *pproduct = &matrices.product;
        InvertMatrix4Affine(pinverse, &pstep->pgeomHull->pxf->matWorld);
        __ml__FRC7MATRIX4T0(pproduct, *pinverse, pstep->field_0x25C->pxf->matWorld);
        matrices.copy = matrices.product;
        GEOM *psource = pstep->field_0x25C;
        GEOM *phull = pstep->pgeomHull;
        QW *pposDst = phull->shapeLocal.apos;
        QW *pposSrc = psource->shapeLocal.apos;
        int count = psource->shapeLocal.cpos;
        while (--count >= 0) {
            QW transformed = TransformPoint(*pposSrc, matrices.copy.row[0], matrices.copy.row[1], matrices.copy.row[2], matrices.copy.row[3]);
            pposSrc++;
            *pposDst = transformed;
            pposDst++;
        }
        GEOM *pgeomHull = pstep->pgeomHull;
        memset(pgeomHull->plvo->avel, 0, pgeomHull->shapeLocal.cpos * sizeof(QW));
        MarkSoOxaDirty(pstep);
    }
}
