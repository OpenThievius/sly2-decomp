// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"

extern "C" void CalculateSinCos__FfPfT1(float rad, float *psin, float *pcos);
extern "C" void LoadRotateMatrixSinCos(MATRIX3 *, QW, QW, QW);

/* the rotation by rad around axis */
extern "C" MATRIX3 LoadRotateMatrixRad(QW axis, float rad) return matResult;
{
    MATRIX3 mat;
    float sine, cosine;
    CalculateSinCos__FfPfT1(rad, &sine, &cosine);
    LoadRotateMatrixSinCos(&mat, VectorHolderLoadWord((const u32 *)&sine).m_q, VectorHolderLoadWord((const u32 *)&cosine).m_q, axis);
    matResult = mat;
}
