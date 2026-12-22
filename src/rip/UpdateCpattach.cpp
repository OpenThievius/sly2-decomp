// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "cm.h"
#include "cplcy.h"
#include "slotso.h"
#include "tank.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
void UpdateCplcy(CPATTACH *);
MATRIX3Q MatMulMatTransMat(MATRIX3Q *, MATRIX3Q *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3Q *, float *, VECTOR *);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
float GSmooth__FfffP3SMPPf(float g, float gTarget, float dt, SMP *psmp, float *pdg);
void SetCmPosMat(CM *, MATRIX4 *);
void SetCmFov(CM *, float);
VECTOR *__as__6VECTORG9VU_VECTOR(VECTOR *, QW);
extern SMP D_002BDAB0;
extern SMP D_002BDAC0;
}

/* the rows of matrix each rotated by the three rows of basis */
static inline MATRIX3Q MulBasis(const MATRIX3Q &matrix, const MATRIX3Q &basis) return product
{
    MATRIX3Q result;
    result.row[0] = TransformVectorRowsFirst(matrix.row[0], basis.row[0], basis.row[1], basis.row[2]);
    product.row[0] = result.row[0];
    result.row[1] = TransformVectorRowsFirst(matrix.row[1], basis.row[0], basis.row[1], basis.row[2]);
    product.row[1] = result.row[1];
    result.row[2] = TransformVectorRowsFirst(matrix.row[2], basis.row[0], basis.row[1], basis.row[2]);
    product.row[2] = result.row[2];
}

/* The tank's camera: at the transform of the object it is attached to; while the tank asks for it and there was no cut, the camera's
   rotation and position each close in on that transform. */
extern "C" void UpdateCpattach(CPATTACH *pcpattach)
{
    UpdateCplcy(pcpattach);
    TANK *ptank = (TANK *)pcpattach->active; /* CPLCY::active holds the object ActivateCplcy was given */
    MATRIX4 mat = *ptank->field_0x1D0->PmatWorld();
    if (B_002DDF40.fCut == 0 && ptank->field_0x1D4 != 0) {
        MATRIX3Q matDelta;
        MATRIX3Q matNew;
        VECTOR axis;
        float rad;
        matDelta = MatMulMatTransMat((MATRIX3Q *)&mat, (MATRIX3Q *)&B_002DDF40.mat);
        DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&matDelta, &rad, &axis);
        if (rad < 0.0001f) {
            matNew = *(MATRIX3Q *)&mat;
        } else {
            float radSmoothed = GSmooth__FfffP3SMPPf(rad, 0.0f, g_2dded0.dt, &D_002BDAB0, 0);
            matNew = MulBasis(*(MATRIX3Q *)&mat, LoadRotateMatrixRad(*(QW *)&axis, radSmoothed));
        }

        QW pos = mat.row[3];
        QW dpos = VectorSub(B_002DDF40.mat.row[3], pos);
        float distance = LaneX(SqrtX(DotProduct(dpos, dpos)));
        QW posNew;
        if (distance < 0.0001f) {
            posNew = pos;
        } else {
            float smoothed = GSmooth__FfffP3SMPPf(distance, 0.0f, g_2dded0.dt, &D_002BDAC0, 0);
            posNew = ScaleAddX(mat.row[3], dpos, VectorHolderFromFloat(smoothed / distance).m_q);
        }
        __as__6VECTORG9VU_VECTOR((VECTOR *)&mat.row[3], posNew);
        *(MATRIX3Q *)&mat = matNew;
        mat.mat[3][3] = 1.0f;
        mat.mat[2][3] = 0.0f;
        mat.mat[1][3] = 0.0f;
        mat.mat[0][3] = 0.0f;
    }
    SetCmPosMat(&B_002DDF40, &mat);
    if (B_002DDF40.radFovTarget != B_002DDF40.radFov)
        B_002DDF40.radFovTarget = ptank->skill;
    else
        SetCmFov(&B_002DDF40, ptank->skill);
}
