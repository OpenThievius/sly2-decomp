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
extern "C" MATRIX3 BuildRotateVectorsMatrix(QW vec1, QW vec2) return __ret
{
    VU_SCALE scale;
    MATRIX3 mat;
    VU_SCALE len1, len2;
    len1.q = SqrtX(SquaredLength(vec1));
    float length1 = LaneX(len1.q);
    len2.q = SqrtX(SquaredLength(vec2));
    if (length1 < 0.0001f || LaneX(len2.q) < 0.0001f) {
        memset((&__ret), 0, sizeof(MATRIX3));
        __ret.mat[2][2] = 1.0f;
        __ret.mat[1][1] = 1.0f;
        __ret.mat[0][0] = 1.0f;
        return;
    }
    QW axis = CrossProduct(vec1, vec2);
    QW lenAxis = SqrtX(SquaredLength(axis));
    if (LaneX(lenAxis) > 1e-8f)
        axis = ScaleByReciprocalX(axis, lenAxis);
    else
        axis = GetPerpendicularVector(vec1);
    scale.q = QuadFromFloat(LaneX(DotProduct(vec1, vec2)) / (LaneX(len1.q) * LaneX(len2.q)));
    scale.q = QuadFromFloat(GLimitAbs__Fff(LaneX(scale.q), 1.0f));
    QW cosine = scale.q;
    float gCos = LaneX(cosine);
    scale.q = QuadFromFloat(Sqrt(1.0f - gCos * gCos));
    LoadRotateMatrixSinCos(&mat, scale.q, cosine, axis);
    memcpy((&__ret), &mat, sizeof(MATRIX3));
    return;
}
