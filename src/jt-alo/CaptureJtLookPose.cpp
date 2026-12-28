/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "sly.h"
#include "asega.h"
#include "vu0inline.h"
#include "types.h"
extern "C" float TFindAsegLabel__FP4ASEG3OID(void *, int);
extern "C" void PredictAsegEffect(ASEG *paseg, ALO *paloRoot, float t, float svt, XF *pxfLeaf, XF *pxfBasis, MATRIX4 *pmat, MATRIX4 *pmatRate);
extern "C" QW DecomposeRotateMatrixEuler(MATRIX3 *pmat);
extern "C" MATRIX4 InvertMatrix4Affine(MATRIX4 *);
extern "C" void CaptureJtLookPose(SLY *psly)
{
    MATRIX4 matPart;
    MATRIX4 matReach;
    MATRIX4 matCane;
    if (psly->pasegLook == 0)
        return;
    float t = TFindAsegLabel__FP4ASEG3OID(psly->pasegLook, 0x167);
    psly->tLookLabel = t;
    PredictAsegEffect(psly->pasegLook, (ALO *)psly, t, 0.0f, ((SO *)psly->apartHide[1])->pxfRoot, psly->pxfRoot, &matPart, 0);
    psly->posLookPart = matPart.row[3];
    PredictAsegEffect(psly->pasegLook, (ALO *)psly, psly->tLookLabel, 0.0f, psly->field_0x19CC, psly->pxfRoot, &matReach, 0);
    psly->posLookReach = matReach.row[3];
    PredictAsegEffect(psly->pasegLook, (ALO *)psly, psly->tLookLabel, 0.0f, psly->pxfCane, psly->pxfRoot, &matCane, 0);
    psly->posLookCane = matCane.row[3];
    psly->eulLookCane = DecomposeRotateMatrixEuler((MATRIX3 *)&matCane);
    MATRIX4 matInv = InvertMatrix4Affine(&matCane);
    psly->posLookLocal = TransformPoint(psly->posLookPart, matInv.row[0], matInv.row[1], matInv.row[2], matInv.row[3]);
}
