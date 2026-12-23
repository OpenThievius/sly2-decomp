// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"

#include "vu0inline.h"
union VU_LANES { QW q; VECTOR v; };

extern "C" {
void BuildXfAngularRateMatrix(MATRIX4 *pmat, XF *pxf, XF *pxfOther, QW pos, QW vel);
void BuildXfLinearRateMatrix(MATRIX4 *pmat, XF *pxf, QW vel);
void BuildXfSpinRateMatrix(MATRIX4 *pmat, XF *pxf, XF *pxfOther, QW vel);
QW DecomposeRotateMatrixEuler(QW *pmat);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, VECTOR *, VECTOR *, VECTOR *);
QW GetXfDofValue(XF *, XF *);
extern QW g_2a2dd0;
}

static inline VectorHolder GetXfPosGoal(XF *pxf)
{
    VectorHolder pos;
    switch (pxf->sub) {
    case 0:
        pos.m_q = GetXfDofValue(pxf, pxf);
        break;
    case 1: {
        VU_LANES vec;
        float tStart = pxf->tMin;
        EvaluateBezierPos__FfffP6VECTORN63(pxf->tMax - tStart, *pxf->ptMin - tStart,
            *pxf->ptMax, pxf->posGoal, pxf->velGoal, pxf->field_0xE0, pxf->accelQ, &vec.v, 0, 0);
        pos.m_q = vec.q;
        break;
    }
    case 2:
    case 3:
    case 4:
        pos.m_q = pxf->posGoal;
        break;
    case 5:
        pos.m_q = DecomposeRotateMatrixEuler(&pxf->posGoal);
        break;
    default:
        pos.m_q = g_2a2dd0;
        break;
    }
    return pos;
}

static inline VectorHolder GetXfVelGoal(XF *pxf)
{
    VectorHolder vel;
    switch (pxf->sub) {
    case 3:
    case 4:
        vel.m_q = pxf->velGoal;
        break;
    case 1: {
        VU_LANES vec;
        float tStart = pxf->tMin;
        EvaluateBezierPos__FfffP6VECTORN63(pxf->tMax - tStart, *pxf->ptMin - tStart,
            *pxf->ptMax, pxf->posGoal, pxf->velGoal, pxf->field_0xE0, pxf->accelQ, 0, &vec.v, 0);
        vel.m_q = vec.q;
        break;
    }
    case 0:
    case 2:
    case 5:
    default:
        vel.m_q = g_2a2dd0;
        break;
    }
    return vel;
}

/* GetXfVelGoal into memory, for the linear rate */
static inline void StoreXfVelGoal(XF *pxf, QW *pvel)
{
    QW vel;
    switch (pxf->sub) {
    case 3:
    case 4:
        vel = pxf->velGoal;
        break;
    case 1: {
        VU_LANES vec;
        float tStart = pxf->tMin;
        EvaluateBezierPos__FfffP6VECTORN63(pxf->tMax - tStart, *pxf->ptMin - tStart,
            *pxf->ptMax, pxf->posGoal, pxf->velGoal, pxf->field_0xE0, pxf->accelQ, 0, &vec.v, 0);
        vel = vec.q;
        break;
    }
    case 0:
    case 2:
    case 5:
    default:
        vel = g_2a2dd0;
        break;
    }
    *pvel = vel;
}

extern "C" MATRIX4 *GetXfLocalRateMatrix(MATRIX4 *pmat, XF *pxf)
{
    switch (pxf->kind) {
    case 0:
    case 3:
    case 10:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 19:
        memset(pmat, 0, sizeof(MATRIX4));
        break;
    default:
    switch (pxf->dof) {
    case 0:
    case 2:
    case 3:
    case 13:
    case 15:
        break;
    case 8:
    case 14: {
        MATRIX4 mat;
        GetXfLocalRateMatrix(&mat, pxf->pxfSource);
        memcpy(pmat, &mat, sizeof(MATRIX4));
        pmat->mat[3][0] = -pmat->mat[3][0];
        pmat->mat[3][1] = -pmat->mat[3][1];
        pmat->mat[3][2] = -pmat->mat[3][2];
        break;
    }
    case 6:
    case 7:
        switch ((short)(pxf->kind - 1)) {
        case 0: case 1: case 6: case 7: case 8: case 10: case 16: case 17: case 19: case 20: {
            MATRIX4 mat;
            BuildXfSpinRateMatrix(&mat, pxf, pxf, pxf->vel);
            memcpy(pmat, &mat, sizeof(MATRIX4));
            break;
        }
        case 4:
        case 5: {
            if (pxf->sub == 5) {
                memset(pmat, 0, sizeof(MATRIX4));
                break;
            }
            VectorHolder pos, vel;
            pos = GetXfPosGoal(pxf);
            vel = GetXfVelGoal(pxf);
            MATRIX4 mat;
            BuildXfAngularRateMatrix(&mat, pxf, pxf, pos.m_q, vel.m_q);
            memcpy(pmat, &mat, sizeof(MATRIX4));
            break;
        }
        }
        break;
    case 1:
    case 4:
    case 5:
    case 9:
    case 10:
    case 11:
    case 12: {
        VU_LANES vel;
        switch ((short)(pxf->kind - 1)) {
        case 0: case 1: case 6: case 7: case 8: case 10: case 16: case 17: case 19: case 20:
            vel.q = pxf->vel;
            break;
        case 4:
        case 5:
            StoreXfVelGoal(pxf, &vel.q);
            break;
        }
        MATRIX4 mat;
        BuildXfLinearRateMatrix(&mat, pxf, vel.q);
        memcpy(pmat, &mat, sizeof(MATRIX4));
        break;
    }
    }
        break;
    }
    return pmat;
}
