// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" void CalculateSinCos__FfPfT1(float, float *, float *);
extern "C" void LoadRotateMatrixSinCos(MATRIX3Q *, QW, QW, QW);
// Near 2: the matrix address is prepared before the last argument transfer.
extern "C" MATRIX3Q *LoadRotateMatrixRad(MATRIX3Q *out, QW axis, float rad)
{
    MATRIX3Q matrix;
    float sine, cosine;
    CalculateSinCos__FfPfT1(rad, &sine, &cosine);
    LoadRotateMatrixSinCos(&matrix, VectorHolderLoadWord((const u32 *)&sine).m_q,
                           VectorHolderLoadWord((const u32 *)&cosine).m_q, axis);
    memcpy(out, &matrix, sizeof(matrix));
    return out;
}
