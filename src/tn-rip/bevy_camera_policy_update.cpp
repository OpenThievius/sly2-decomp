// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "cm.h"
#include "cplcy.h"
#include "matrix3q.h"
#include "vu0inline.h"

struct CPDEFI;
struct JOY;

/* one end of a blend: the camera's position, its euler angles and its field of view */
struct CPSTATE {
    /* 0x0 */ VECTOR pos;
    /* 0x10 */ VECTOR euler;
    /* 0x20 */ float radFov;
};

extern "C" {
void UpdateCplcy(CPPOLICY *, CPDEFI *, JOY *);
MATRIX3 *LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(MATRIX3 *, QW);
VECTOR *__as__6VECTORG9VU_VECTOR(VECTOR *, QW);
void SetCmFov(CM *, float);
void SetCmPosMat(CM *, MATRIX4 *);
extern QW D_002BDA70[]; /* the coefficients of u^3, u^2 and u of each easing curve */
}

static inline float Clamp(float value, float low, float high) {
    if (value < low) return low;
    if (high < value) return high;
    return value;
}

extern "C" void bevy_camera_policy_update(CPPOLICY *self, CPDEFI *pcpdefi, JOY *pjoy)
{
    QW blended[2]; /* the position, then the euler angles */
    MATRIX4 placed;
    UpdateCplcy(self, pcpdefi, pjoy);
    float elapsed = g_2dded0.t - B_002DDF40.tActivateCplcy;
    float u = Clamp(elapsed / self->holder->duration, 0.0f, 1.0f);
    VECTOR powers;
    powers.y = u * u;
    powers.x = powers.y * u;
    powers.z = u;
    CPHOLDER *pblend = self->holder;
    u = LaneXMoved(DotProduct(*(QW *)&powers, D_002BDA70[pblend->icurve]));
    float uFrom = 1.0f - u;
    {
        QW scaleFrom = VectorHolderFromFloat(uFrom).m_q;
        QW from = *(QW *)&pblend->pfrom->pos;
        QW scaleTo = VectorHolderFromFloat(u).m_q;
        QW to = *(QW *)&pblend->pto->pos;
        blended[0] = BlendX(scaleFrom, from, scaleTo, to);
    }
    {
        QW scaleFrom = VectorHolderFromFloat(uFrom).m_q;
        QW from = *(QW *)&pblend->pfrom->euler;
        QW scaleTo = VectorHolderFromFloat(u).m_q;
        QW to = *(QW *)&pblend->pto->euler;
        blended[1] = BlendX(scaleFrom, from, scaleTo, to);
    }
    float radFov = uFrom * pblend->pfrom->radFov + u * pblend->pto->radFov;
    MATRIX3Q rotation;
    LoadRotateMatrixEuler__FP6VECTORP7MATRIX3((MATRIX3 *)&rotation, blended[1]);
    __as__6VECTORG9VU_VECTOR((VECTOR *)&placed.row[3], blended[0]);
    MATRIX4 *pmat = &placed; // retail: placed's address in $s0 for the rows and mat[3][3], sp-relative stores for the three w lanes
    *(MATRIX3Q *)pmat = rotation;
    placed.mat[2][3] = 0.0f;
    placed.mat[1][3] = 0.0f;
    placed.mat[0][3] = 0.0f;
    pmat->mat[3][3] = 1.0f;
    SetCmPosMat(&B_002DDF40, pmat);
    SetCmFov(&B_002DDF40, radFov);
}
