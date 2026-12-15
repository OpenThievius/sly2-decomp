/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "rip.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" float g_2c2010, g_2c2014, g_2c2018, g_2c2020, g_2c2024, g_2c2028, g_2c202c;
extern "C" float g_2dded0[4];
extern "C" QW g_2a2da0;
extern "C" void LoadRotateMatrixRad(MATRIX3Q *, float, QW);
extern "C" float SProjectVector__FP6VECTORT0(QW, QW, QW *, QW *);
extern "C" void ProjectRipTransform__FP3RIPf(RIP *);
extern "C" void ProjectLeafTransform__FP4LEAFf(RIP *leaf)
{
    QW original = leaf->field_0x40;
    float t = LaneX(DotProduct(leaf->field_0x90, original));
    float angle = g_2c2010 + t * (g_2c2014 + t * g_2c2018);
    if (angle < g_2c2020)
        angle = g_2c2020;
    else if (g_2c2024 < angle)
        angle = g_2c2024;
    MATRIX3Q mat;
    LoadRotateMatrixRad(&mat, angle * g_2dded0[1], leaf->field_0x50);
    QW axis = TransformVectorRowsFirst(leaf->field_0x90, mat.row[0], mat.row[1], mat.row[2]);
    QW x = TransformVectorRowsFirst(original, mat.row[0], mat.row[1], mat.row[2]);
    QW y = TransformVectorRowsFirst(leaf->field_0x50, mat.row[0], mat.row[1], mat.row[2]);
    QW z = TransformVectorRowsFirst(leaf->field_0x60, mat.row[0], mat.row[1], mat.row[2]);
    float saved = leaf->field_0xC4;
    leaf->field_0x90 = axis;
    leaf->field_0x40 = x;
    leaf->field_0x50 = y;
    leaf->field_0x60 = z;
    leaf->field_0xC4 = 0.0f;
    QW projected, residual;
    SProjectVector__FP6VECTORT0(axis, original, &projected, &residual);
    QW length = SqrtX(SquaredLength(projected));
    float distance = LaneX(length);
    QW direction;
    if (distance < 0.0001f)
        direction = g_2a2da0;
    else
        direction = ScaleByReciprocalX(projected, length);
    float scale = 1.0f + saved * g_2dded0[1];
    float correction = (1.0f + g_2c202c * g_2dded0[1]) * (distance - g_2c2028);
    leaf->field_0x90 = BlendX(VectorFromFloat(scale), direction, VectorFromFloat(g_2c2028 + correction), residual);
    ProjectRipTransform__FP3RIPf(leaf);
    leaf->field_0xC4 = saved;
}
