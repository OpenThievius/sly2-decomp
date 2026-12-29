// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "cm.h"
#include "cplcy.h"
#include "smp.h"
#include "tank.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"

#define CLOSE_ENOUGH 0.0001f /* a turn or a distance not worth smoothing */

extern "C" {
void UpdateCplcy(struct CPLCY *pcplcy, struct CPDEFI *pcpdefi, struct JOY *pjoy);
MATRIX3Q MatMulMatTransMat(MATRIX3Q *, MATRIX3Q *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3 *pmat, float *prad, VECTOR *pnormal);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
float GSmooth__FfffP3SMPPf(float g, float gTarget, float dt, SMP *psmp, float *pdg);
void SetCmFov(CM *, float);
QW *__as__6VECTORG9VU_VECTOR(QW *self, QW value);
extern SMP g_smpCpattachAngle; /* how the turn closes in */
extern SMP g_smpCpattachDistance; /* how the distance closes in */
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
extern "C" void UpdateCpattach(CPATTACH *policy, CPDEFI *pcpdefi, JOY *pjoy)
{
    UpdateCplcy(policy, pcpdefi, pjoy);
    TANK *tank = (TANK *)policy->active; /* CPLCY::active holds the object ActivateCplcy was given */
    MATRIX4 mat = *tank->field_0x1D0->PmatWorld();
    if (g_cm.fCut == 0 && tank->field_0x1D4 != 0) {
        MATRIX3Q turnToTarget;
        MATRIX3Q rotationNew;
        VECTOR axis;
        float angle;
        turnToTarget = MatMulMatTransMat((MATRIX3Q *)&mat, (MATRIX3Q *)&g_cm.mat);
        DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR((MATRIX3 *)&turnToTarget, &angle, &axis);
        if (angle < CLOSE_ENOUGH) {
            rotationNew = *(MATRIX3Q *)&mat;
        } else {
            float angleSmoothed = GSmooth__FfffP3SMPPf(angle, 0.0f, g_2dded0.dt, &g_smpCpattachAngle, 0);
            rotationNew = MulBasis(*(MATRIX3Q *)&mat, LoadRotateMatrixRad(*(QW *)&axis, angleSmoothed));
        }

        QW pos = mat.row[3];
        QW offset = VectorSub(g_cm.mat.row[3], pos);
        float distance = LaneX(SqrtX(DotProduct(offset, offset)));
        QW posNew;
        if (distance < CLOSE_ENOUGH) {
            posNew = pos;
        } else {
            float distanceSmoothed = GSmooth__FfffP3SMPPf(distance, 0.0f, g_2dded0.dt, &g_smpCpattachDistance, 0);
            posNew = ScaleAddX(mat.row[3], offset, VectorHolderFromFloat(distanceSmoothed / distance).m_q);
        }
        __as__6VECTORG9VU_VECTOR(&mat.row[3], posNew);
        *(MATRIX3Q *)&mat = rotationNew;
        mat.mat[3][3] = 1.0f;
        mat.mat[2][3] = 0.0f;
        mat.mat[1][3] = 0.0f;
        mat.mat[0][3] = 0.0f;
    }
    SetCmPosMat(&g_cm, &mat);
    if (g_cm.radFovTarget != g_cm.radFov)
        g_cm.radFovTarget = tank->skill; /* the field of view is read from TANK::skill */
    else
        SetCmFov(&g_cm, tank->skill);
}
