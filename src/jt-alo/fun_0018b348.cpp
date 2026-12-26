/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "sly.h"
#include "asega.h"
#include "vu0inline.h"
extern "C" float TFindAsegLabel__FP4ASEG3OID(void *, int);
extern "C" void PredictAsegEffect(void *, float, SLY *, float, void *, void *, MATRIX4 *, MATRIX4 *);
extern "C" QW DecomposeRotateMatrixEuler(MATRIX4 *);
extern "C" MATRIX4 InvertMatrix4Affine(MATRIX4 *);
extern "C" void func_0018B348(SLY *psly)
{
    MATRIX4 matA;
    MATRIX4 matB;
    MATRIX4 matC;
    if (psly->pasegLook == 0)
        return;
    float t = TFindAsegLabel__FP4ASEG3OID(psly->pasegLook, 0x167);
    psly->tLookLabel = t;
    PredictAsegEffect(psly->pasegLook, t, psly, 0.0f, ((SO *)psly->apartHide[1])->pxfRoot, psly->pxfRoot, &matA, 0);
    psly->posLookPart = *(QW *)&matA.mat[3][0];
    PredictAsegEffect(psly->pasegLook, psly->tLookLabel, psly, 0.0f, psly->field_0x19CC, psly->pxfRoot, &matB, 0);
    psly->posLookReach = *(QW *)&matB.mat[3][0];
    PredictAsegEffect(psly->pasegLook, psly->tLookLabel, psly, 0.0f, psly->pxfCane, psly->pxfRoot, &matC, 0);
    psly->posLookCane = *(QW *)&matC.mat[3][0];
    psly->eulLookCane = DecomposeRotateMatrixEuler(&matC);
    MATRIX4 matInv = InvertMatrix4Affine(&matC);
    psly->posLookLocal = TransformPoint(psly->posLookPart, *(QW *)&matInv.mat[0][0], *(QW *)&matInv.mat[1][0], *(QW *)&matInv.mat[2][0], *(QW *)&matInv.mat[3][0]);
}
