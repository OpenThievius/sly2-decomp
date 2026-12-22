// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sly.h"
#include "vu0inline.h"
#include "matrix3q.h"
struct SMP;
extern "C" QW g_2a2dc0;
extern "C" SMP D_002BF548;
extern "C" void AddSoAcceleration(JT *, QW);
extern "C" QW PosLoWorld(void *);
extern "C" void BuildRotateVectorsMatrix(MATRIX3Q *, QW, QW);
extern "C" int LoadRotateMatrixRad(MATRIX3Q *, float, QW);
extern "C" void AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(JT *, MATRIX3Q *, SMP *);
extern "C" void PresetJtAccelHang__FP2JT(SLY *pjt)
{
    QW avecHang[2];
    MATRIX3Q aim;
    MATRIX3Q heading;
    MATRIX3Q goal;
    MATRIX3Q mat;
    MATRIX3Q product;
    AddSoAcceleration(pjt, pjt->field_0x1910);
    QW posHang = PosLoWorld(pjt->ploJtcs);
    avecHang[0] = posHang;
    QW dir = VectorSub(posHang, PosLoWorld(pjt));
    avecHang[1] = dir;
    BuildRotateVectorsMatrix(&mat, g_2a2dc0, dir);
    aim = mat;
    LoadRotateMatrixRad(&mat, pjt->radHeading, g_2a2dc0);
    heading = mat;
    product.row[0] = TransformVectorRowsFirst(heading.row[0], aim.row[0], aim.row[1], aim.row[2]);
    mat.row[0] = product.row[0];
    product.row[1] = TransformVectorRowsFirst(heading.row[1], aim.row[0], aim.row[1], aim.row[2]);
    mat.row[1] = product.row[1];
    product.row[2] = TransformVectorRowsFirst(heading.row[2], aim.row[0], aim.row[1], aim.row[2]);
    mat.row[2] = product.row[2];
    goal = mat;
    AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(pjt, &goal, &D_002BF548);
}
