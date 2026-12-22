// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sly.h"
#include "stepguard.h"
#include "asega.h"
#include "act.h"
#include "xf.h"
#include "lm.h"
#include "matrix3q.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu.h"
#include "vu0inline.h"

/* the guard's rig: an SO; func_0018B460 reads the transform Sly looks at in it */
struct RIGOBJ : SO {
    /* 0x150 */ XF *pxfLook;
};

extern "C" {
QW ConvertXfPos(XF *from, XF *to, QW position);
QW ConvertXfVec(XF *from, XF *to, QW vector);
void PredictXfTransform(XF *pxf, XF *pxfRef, float dt, MATRIX4 *pmat, float *pvel);
void func_002046F0(void *pstep, void *plo);
void SetActadjOffset(ACTADJ *pactadj, QW offset);
float atan2f(float y, float x);
MATRIX3Q *LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(MATRIX3Q *, QW);
VECTOR *__as__6VECTORG9VU_VECTOR(VECTOR *, QW);
extern float D_002BF380;
extern float D_002BF3A0;
extern float D_002BF3B8;
extern float D_002BF3BC;
extern QW D_002BF390;
extern LM D_002BF3A8;
extern LM D_002BF3B0;
}
float GLimitLm(LM *, float);

static inline QW operator*(QW v, VU_VALUE scale)
{
    return VectorScaleX(v, scale.m_q);
}

static inline QW operator*(VU_VALUE scale, QW v)
{
    return VectorScaleX(v, scale.m_q);
}

extern "C" void func_0018B460(SLY *psly)
{
    ASEGA *pasega = (ASEGA *)psly->field_0x1030;
    float dtLook = (psly->tLookLabel - pasega->tLocal) / pasega->svtLocal;
    if (psly->field_0x10DC && psly->field_0x10DC->prig) {
        if (0.0f < dtLook) {
            func_002046F0(psly, psly->field_0x10DC->prig);
            MATRIX4 mat;
            PredictXfTransform(psly->field_0x10DC->prig->pxfLook, 0, D_002BF380 < dtLook ? D_002BF380 : dtLook, &mat, 0);
            MATRIX4 node;
            VECTOR vecAim;
            MATRIX3Q eul;
            QW posAim = ConvertXfPos(0, psly->pxfRoot, TransformPoint(D_002BF390, mat.row[0], mat.row[1], mat.row[2], mat.row[3]));
            float radAim = atan2f(-LaneZInGeneralRegister(posAim), D_002BF3A0 * LaneX(posAim));
            QW eulPan = VectorFromFloats3(0.0f, GLimitLm(&D_002BF3A8, radAim), 0.0f);
            *(QW *)&vecAim = eulPan;
            LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(&eul, VectorAdd(psly->eulLookCane, eulPan));
            MATRIX4 *pmat = &node; // retail: node's address in $s0 for the rows and mat[3][3], sp-relative stores for the three w lanes
            __as__6VECTORG9VU_VECTOR((VECTOR *)&pmat->row[3], psly->posLookCane);
            pmat->row[0] = eul.row[0];
            pmat->row[1] = eul.row[1];
            pmat->row[2] = eul.row[2];
            node.mat[2][3] = 0.0f;
            node.mat[1][3] = 0.0f;
            node.mat[0][3] = 0.0f;
            pmat->mat[3][3] = 1.0f;
            XF *pxfHide = ((SO *)psly->apartHide[0])->pxfLinear;
            QW toAim = VectorSub(posAim, TransformPoint(psly->posLookLocal, node.row[0], node.row[1], node.row[2], node.row[3]));
            XF *pxfShift = pxfHide->pxfParent;
            float xShift = LaneX(ConvertXfVec(psly->pxfRoot, pxfShift, toAim));
            QW vecShift = VectorFromFloats3(GLimitLm(&D_002BF3B0, xShift), 0.0f, 0.0f);
            *(QW *)&vecAim = vecShift;
            QW dposFree = VectorSub(toAim, ConvertXfVec(pxfShift, psly->pxfRoot, vecShift));
            float dist = LaneX(SqrtX(SquaredLength(VectorSub(VectorAdd(psly->posLookCane, dposFree), psly->posLookReach))));
            int inReach = dist < D_002BF3B8; // retail: the comparison goes to a register as 0 or 1 before the branch
            if (inReach) {
                SetActadjOffset(psly->plookatBit6, eulPan);
                SetActadjOffset(psly->alookat[2], dposFree);
                SetActadjOffset(psly->plookatBit5, vecShift);
                psly->field_0x1BD4 = 1;
                psly->tLook = g_2dded0.t;
                return;
            }
        }
    }
    float dtLeft = psly->tLook + D_002BF3BC - g_2dded0.t;
    float dtLeftAfter = dtLeft - g_2dded0.dt;
    float uFade = 0.0f < dtLeftAfter ? dtLeftAfter / dtLeft : 0.0f;
    QW fade = VectorHolderMoveFloat(uFade).m_q;
    SetActadjOffset(psly->plookatBit6, psly->plookatBit6->offset * VU_VALUE(fade));
    SetActadjOffset(psly->alookat[2], VU_VALUE(fade) * psly->alookat[2]->offset);
    SetActadjOffset(psly->plookatBit5, psly->plookatBit5->offset * VU_VALUE(fade));
    psly->field_0x1BD4 = 0;
}
