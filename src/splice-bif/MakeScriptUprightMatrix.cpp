// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "crefhelpers.h"
#include "matrix3q.h"
struct CFrame;
extern "C" {
CRef *CopyScriptValue(CRef *, CRef *);
void TiltMatUpright__FP7MATRIX3N20(void *, void *, void *);
QW *__as__6VECTORG9VU_VECTOR(QW *self, QW value);
}

// Script built-in: a matrix with its rotation turned upright and its translation kept.
extern "C" CRef *MakeScriptUprightMatrix(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    MATRIX3Q upright;
    TiltMatUpright__FP7MATRIX3N20(arguments[0].m_tag.m_pmatrix, 0, &upright);
    TaggedRef turned(TAGK_Matrix);
    MATRIX4 *matrix = turned.m_tag.m_pmatrix;
    __as__6VECTORG9VU_VECTOR(&matrix->row[3], arguments[0].m_tag.m_pmatrix->row[3]);
    matrix->row[0] = upright.row[0];
    matrix->row[1] = upright.row[1];
    matrix->row[2] = upright.row[2];
    matrix->mat[1][3] = 0.0f;
    matrix->mat[2][3] = 0.0f;
    matrix->mat[0][3] = 0.0f;
    matrix->mat[3][3] = 1.0f;
    CopyScriptValue(result, &turned);
    return result;
}
