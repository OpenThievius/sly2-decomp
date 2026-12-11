// SPDX-License-Identifier: GPL-3.0-or-later
// UpdateXfMirror 0x1604E8: bring a mirrored XF's local position and rotation up to date from the transform it
// mirrors, expressed in the parent's space, then stamp it with a new generation.
#include "sly2.h"
#include "sw.h"
#include "xf.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"

/* header proposal (xf.h): the XF::pxfmirror record */
struct XFMIRROR {
    /* 0x0 */ XF *pxfSource;   /* the transform mirrored */
    /* 0x4 */ XF *pxf;         /* the mirror: its pxfParent's space is the target */
    /* 0x8 */ s32 fPosition;   /* update the position */
    /* 0xC */ s32 fRotation;   /* update the rotation */
};

extern "C" void InvertMatrix4Affine(MATRIX4 *, MATRIX4 *);
extern "C" void __as__6VECTORG9VU_VECTOR(void *, QW);
extern "C" void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3Q *);
extern "C" SW B_003DD490;

extern "C" void UpdateXfMirror(void *unused, XFMIRROR *pmirror)
{
    MATRIX3Q rotation;
    if (pmirror->fPosition != 0)
    {
        MATRIX4 inverse;
        InvertMatrix4Affine(&inverse, &pmirror->pxf->pxfParent->matWorld);
        XF *pxfMirror = pmirror->pxf;
        QW position = TransformPoint(pmirror->pxfSource->matWorld.row[3], inverse.row[0], inverse.row[1], inverse.row[2], inverse.row[3]);
        __as__6VECTORG9VU_VECTOR(&pxfMirror->mat.row[3], position);
        pxfMirror->mat.mat[3][3] = 1.0f;
    }
    if (pmirror->fRotation != 0)
    {
        MATRIX3Q rotated;
        MATRIX3Q inverse;
        MATRIX3Q product;
        InvertMatrix3(&inverse, (const MATRIX3Q *)&pmirror->pxf->pxfParent->matWorld);
        const MATRIX3Q *source = (const MATRIX3Q *)&pmirror->pxfSource->matWorld;
        product.row[0] = rotated.row[0] = TransformVector(source->row[0], inverse.row[0], inverse.row[1], inverse.row[2]);
        product.row[1] = rotated.row[1] = TransformVector(source->row[1], inverse.row[0], inverse.row[1], inverse.row[2]);
        product.row[2] = rotated.row[2] = TransformVector(source->row[2], inverse.row[0], inverse.row[1], inverse.row[2]);
        rotation = rotated;
        NormalizeRotateMatrix3__FP7MATRIX3(&rotation);
        XF *pxfMirror = pmirror->pxf;
        pxfMirror->mat.row[0] = rotation.row[0];
        pxfMirror->mat.row[1] = rotation.row[1];
        pxfMirror->mat.row[2] = rotation.row[2];
        pxfMirror->mat.mat[0][3] = 0.0f;
        pxfMirror->mat.mat[1][3] = 0.0f;
        pxfMirror->mat.mat[2][3] = 0.0f;
    }
    s32 generation = B_003DD490.generation + 1;
    B_003DD490.generation = generation;
    pmirror->pxf->generation = generation;
}
