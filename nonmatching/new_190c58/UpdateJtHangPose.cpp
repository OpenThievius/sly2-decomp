// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
#include "xf.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "clock.h"
extern "C" QW g_2a2da0;
extern "C" QW g_2a2dd0;
extern "C" float D_002BF594;
extern "C" float D_002BF598[];
extern "C" QW PosLoWorld(void *);
extern "C" QW ConvertXfVec(int, XF *, QW);
extern "C" void BuildRotateVectorsMatrix(MATRIX3Q *, QW, QW);
extern "C" void LoadRotateMatrixRad(MATRIX3Q *, QW, float);
extern "C" QW DecomposeRotateMatrixEuler(MATRIX3Q *);
extern "C" void func_0012D108(void *, QW);
extern "C" QW PosSmooth(QW, QW, void *, int, float);
static inline MATRIX3Q MultiplyRotation(const MATRIX3Q &rotation, const MATRIX3Q &basis)
{
    MATRIX3Q result;
    result.row[0] = TransformVectorRowsFirst(rotation.row[0], basis.row[0], basis.row[1], basis.row[2]);
    result.row[1] = TransformVectorRowsFirst(rotation.row[1], basis.row[0], basis.row[1], basis.row[2]);
    result.row[2] = TransformVectorRowsFirst(rotation.row[2], basis.row[0], basis.row[1], basis.row[2]);
    return result;
}
extern "C" void UpdateJtHangPose(SLY *sly)
{
    QW pos = PosLoWorld(sly->ploJtcs);
    QW direction = ConvertXfVec(0, sly->pxfCane->pxfParent, VectorSub(pos, sly->field_0x19CC->matWorld.row[3]));
    MATRIX3Q pose;
    MATRIX3Q basis;
    MATRIX3Q rotation;
    BuildRotateVectorsMatrix(&basis, g_2a2da0, direction);
    LoadRotateMatrixRad(&rotation, g_2a2da0, D_002BF594);
    pose = MultiplyRotation(rotation, basis);
    func_0012D108(sly->field_0x1A00, DecomposeRotateMatrixEuler(&pose));
    sly->posHangOffset = PosSmooth(sly->posHangOffset, g_2a2dd0, D_002BF598, 0, g_2dded0.dt);
}
