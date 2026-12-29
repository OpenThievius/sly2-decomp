// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "sly2.h"
#include "jt.h"
#include "pipe.h"
#include "jtpipe.h"
#include "clock.h"
#include "asega.h"
#include "matrix3q.h"

extern "C" {
MATRIX4 *PmatLoWorld(LO *plo);
MATRIX3Q MatMulMatTransMat(MATRIX3Q *pmatLeft, MATRIX3Q *pmatRight);
struct VU_VECTOR;
void EvaluateBezierMat(float dt, float t, float gScale, MATRIX3Q *pmatStart, QW wStart, MATRIX3Q *pmatEnd, QW wEnd, MATRIX3Q *pmatOut, VU_VECTOR *pwOut);
extern QW g_2a2dd0;
}
void GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(PIPE *ppipe, float s, int fReverse, MATRIX3Q *pmat);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3Q *pmat, float *pRad, VECTOR *pAxis);

void PresetJtAccelPipe(JT *pipeJt)
{
    JTPIPE *ppipe = (JTPIPE *)pipeJt;
    MATRIX3Q matGoal;
    MATRIX3Q matTarget;
    MATRIX3Q matRot;
    VECTOR axis;
    float rad;
    GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(ppipe->ppath, ppipe->s, ppipe->fReverse == 0, &matGoal);
    if (ppipe->state == JTPIPES_Mount || ppipe->state == JTPIPES_Turn) {
        /* reach the goal by the end of the animation, in no less than one frame */
        float dtFrame = g_2dded0.dt;
        ASEGA *pasega = (ASEGA *)ppipe->pjt->field_0x1030;
        float tRemain = pasega->paseg->tLength - pasega->tLocal;
        float dt = tRemain > dtFrame ? tRemain : dtFrame;
        MATRIX3Q *pmatJt = (MATRIX3Q *)PmatLoWorld(ppipe->pjt);
        QW w = ppipe->pjt->Slot34();
        EvaluateBezierMat(dt, dtFrame, 1.0f, pmatJt, w, &matGoal, g_2a2dd0, &matTarget, 0);
    } else {
        matTarget = matGoal;
    }
    matRot = MatMulMatTransMat((MATRIX3Q *)PmatLoWorld(ppipe->pjt), &matTarget);
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&matRot, &rad, &axis);
    VectorHolder scale = VectorHolderFromFloat(rad / g_2dded0.dt);
    ppipe->pjt->Slot36(VectorScaleX(*(QW *)&axis, scale.m_q));
}
