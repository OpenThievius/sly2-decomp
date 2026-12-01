// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
// Draft: builds the rotation taking vec1 onto vec2 (axis = normalised vec1 x vec2, or a perpendicular of vec1
// when they are parallel; cos = clamp(vec1.vec2 / (|vec1||vec2|), +-1), sin = sqrt(1 - cos^2)); identity when
// either vector is shorter than 0.0001. Returns pmat.
extern "C" QW GetPerpendicularVector(QW);
extern "C" void LoadRotateMatrixSinCos(MATRIX3 *, QW, QW, QW);
extern "C" float GLimitAbs__Fff(float, float);
union VU_SCALE { QW q; VECTOR v; };
extern "C" MATRIX3 *BuildRotateVectorsMatrix(MATRIX3 *pmat, QW vec1, QW vec2)
{
    VU_SCALE len1, len2, axisHolder;
    len1.q = SqrtX(SquaredLength(vec1));
    len2.q = SqrtX(SquaredLength(vec2));
    if (LaneX(len1.q) < 0.0001f || LaneX(len2.q) < 0.0001f) {
        memset(pmat, 0, sizeof(MATRIX3));
        pmat->mat[0][0] = 1.0f;
        pmat->mat[2][2] = 1.0f;
        pmat->mat[1][1] = 1.0f;
        return pmat;
    }
    QW axis = CrossProduct(vec1, vec2);
    axisHolder.q = axis;
    QW lenAxis = SqrtX(SquaredLength(axis));
    if (LaneX(lenAxis) > 1e-8f)
        axis = ScaleByReciprocalX(axis, lenAxis);
    else
        axis = GetPerpendicularVector(vec1);
    float gCos = GLimitAbs__Fff(LaneX(DotProduct(vec1, vec2)) / (LaneX(len1.q) * LaneX(len2.q)), 1.0f);
    float gSin = Sqrt(1.0f - gCos * gCos);
    MATRIX3 mat;
    LoadRotateMatrixSinCos(&mat, QuadFromFloat(gSin), QuadFromFloat(gCos), axis);
    memcpy(pmat, &mat, sizeof(MATRIX3));
    return pmat;
}
