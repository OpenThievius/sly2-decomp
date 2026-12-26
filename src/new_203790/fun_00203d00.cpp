// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "step.h"
#include "geom.h"
extern "C" {
void InvertMatrix4Affine(MATRIX4 *, const MATRIX4 *);
void __ml__FRC7MATRIX4T0(MATRIX4 *, const MATRIX4 &, const MATRIX4 &);
void func_001F4BF8(STEP *);
}
extern "C" void func_00203D00(STEP *pstep, GEOM *src, int recompute)
{
    pstep->field_0x25C = src;
    if (recompute != 0) {
        struct { MATRIX4 copy; MATRIX4 product; MATRIX4 inverse; } l;
        MATRIX4 *pinverse = &l.inverse;
        MATRIX4 *pproduct = &l.product;
        InvertMatrix4Affine(pinverse, (const MATRIX4 *)&pstep->pgeomHull->pxf->matWorld);
        __ml__FRC7MATRIX4T0(pproduct, *pinverse, *(const MATRIX4 *)&pstep->field_0x25C->pxf->matWorld);
        l.copy = l.product;
        GEOM *psrc = pstep->field_0x25C;
        GEOM *phull = pstep->pgeomHull;
        QW *dst = phull->shapeLocal.apos;
        QW *pos = psrc->shapeLocal.apos;
        int count = psrc->shapeLocal.cpos;
        count--;
        while (count >= 0) {
            QW transformed = TransformPoint(*pos, l.copy.row[0], l.copy.row[1], l.copy.row[2], l.copy.row[3]);
            count--;
            pos++;
            *dst = transformed;
            dst++;
        }
        GEOM *hull = pstep->pgeomHull;
        memset(hull->plvo->avel, 0, hull->shapeLocal.cpos << 4);
        func_001F4BF8(pstep);
    }
}
