// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "sly2.h"
#include "jt.h"
#include "pipe.h"
#include "clock.h"
#include "matrix3q.h"

/* The pipe state at the start of JTPIPE, as in func_0019E950. */
struct JTPIPE {
    JT *pjt;
    s32 state;
    f32 tState;
    PIPE *ppath;
    f32 s;
    f32 sv;
    s32 fReverse;
};
struct WORLDCLOCK { u8 unknown_0x0[0x74]; float t; };
struct JTWORLD { u8 unknown_0x0[0x14]; WORLDCLOCK *pclock; u8 unknown_0x18[0x4]; float tDelta; };

extern "C" {
MATRIX3Q *PmatLoWorld(void *);
void MatMulMatTransMat(MATRIX3Q *pmatOut, MATRIX3Q *pmatLeft, MATRIX3Q *pmatRight);
void EvaluateBezierMat(float dt, float t, float gScale, MATRIX3Q *pmatStart, QW wStart, MATRIX3Q *pmatEnd, QW wEnd, MATRIX3Q *pmatOut, QW *pwOut);
extern QW g_2a2dd0;
}
void GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(PIPE *ppipe, int fReverse, float s, MATRIX3Q *pmat);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3Q *pmat, float *pRad, VECTOR *pAxis);

void PresetJtAccelPipe(JT *pipeJt)
{
    JTPIPE *ppipe = (JTPIPE *)pipeJt;
    MATRIX3Q matGoal;
    MATRIX3Q matTarget;
    MATRIX3Q matRot;
    VECTOR axis;
    float rad;
    GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(ppipe->ppath, ppipe->fReverse == 0, ppipe->s, &matGoal);
    if (ppipe->state == 0 || ppipe->state == 4) {
        float tNow = g_2dded0.dt;
        JTWORLD *pworld = (JTWORLD *)ppipe->pjt->field_0x1030;
        float tRemain = pworld->pclock->t - pworld->tDelta;
        float dt = tRemain > tNow ? tRemain : tNow;
        MATRIX3Q *pmatJt = PmatLoWorld(ppipe->pjt);
        QW w = ppipe->pjt->Slot34();
        EvaluateBezierMat(dt, tNow, 1.0f, pmatJt, w, &matGoal, g_2a2dd0, &matTarget, 0);
    } else {
        matTarget = matGoal;
    }
    MATRIX3Q *pmatUse = &matTarget;
    {
        MATRIX3Q matDelta;
        MatMulMatTransMat(&matDelta, PmatLoWorld(ppipe->pjt), pmatUse);
        matRot = matDelta;
    }
    DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&matRot, &rad, &axis);
    VectorHolder scale = VectorHolderFromFloat(rad / g_2dded0.dt);
    ppipe->pjt->Slot36(VectorScaleX(*(QW *)&axis, scale.m_q));
}
