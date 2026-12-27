// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sly.h"
#include "vu0inline.h"
#include "matrix3q.h"
struct SMP;
extern "C" QW g_2a2dc0;
extern "C" SMP D_002BF548;
struct SO;
extern "C" void AddSoAcceleration(SO *pso, QW dv);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void BuildRotateVectorsMatrix(MATRIX3Q *, QW, QW);
extern "C" void LoadRotateMatrixRad(MATRIX3Q *, float, QW);
extern "C" void AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(JT *, MATRIX3Q *, SMP *);
extern "C" void PresetJtAccelHang__FP2JT(SLY *psly)
{
    QW avecHang[2];
    MATRIX3Q basis;
    MATRIX3Q rotation;
    MATRIX3Q pose;
    MATRIX3Q mat;
    MATRIX3Q product;
    AddSoAcceleration(psly, psly->field_0x1910);
    QW posHang = PosLoWorld(psly->ploJtcs);
    avecHang[0] = posHang;
    QW dir = VectorSub(posHang, PosLoWorld(psly));
    avecHang[1] = dir;
    BuildRotateVectorsMatrix(&mat, g_2a2dc0, dir);
    basis = mat;
    LoadRotateMatrixRad(&mat, psly->radHeading, g_2a2dc0);
    rotation = mat;
    product.row[0] = TransformVectorRowsFirst(rotation.row[0], basis.row[0], basis.row[1], basis.row[2]);
    mat.row[0] = product.row[0];
    product.row[1] = TransformVectorRowsFirst(rotation.row[1], basis.row[0], basis.row[1], basis.row[2]);
    mat.row[1] = product.row[1];
    product.row[2] = TransformVectorRowsFirst(rotation.row[2], basis.row[0], basis.row[1], basis.row[2]);
    mat.row[2] = product.row[2];
    pose = mat;
    AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(psly, &pose, &D_002BF548);
}
