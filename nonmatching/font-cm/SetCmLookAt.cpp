// SPDX-License-Identifier: GPL-3.0-or-later
#include "cm.h"
#include "vu0inline.h"
#include "matrix3q.h"

extern "C" void DecomposeSphere(QW, float *, float *, float *);
extern "C" MATRIX3 *LoadRotateMatrixPanTilt(MATRIX3 *, float, float);
extern "C" QW *__as__6VECTORG9VU_VECTOR(QW *, QW);
extern "C" void UpdateCmMat4(CM *);

extern "C" void SetCmLookAt(CM *pcm, float dPan, float dTilt, QW posEye, QW posTarget)
{
    MATRIX3Q mat;
    float pan, tilt;
    QW *rows = pcm->mat.row;
    DecomposeSphere(VectorSub(posTarget, posEye), &pan, &tilt, 0);
    LoadRotateMatrixPanTilt((MATRIX3 *)&mat, pan + dPan, tilt + dTilt);
    __as__6VECTORG9VU_VECTOR(&rows[3], posEye);
    rows[0] = mat.row[0];
    rows[1] = mat.row[1];
    rows[2] = mat.row[2];
    ((float *)&rows[1])[3] = 0.0f;
    ((float *)&rows[2])[3] = 0.0f;
    ((float *)&rows[0])[3] = 0.0f;
    ((float *)&rows[3])[3] = 1.0f;
    UpdateCmMat4(pcm);
}
