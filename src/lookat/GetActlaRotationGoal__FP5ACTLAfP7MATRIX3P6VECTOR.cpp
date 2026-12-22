// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "alo.h"
#include "clock.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
extern SW B_003DD490;
extern QW g_2a2dd0;
extern const float D_002A45A8;
LO *PloFindSwObject_thunk(SW *, int, int, LO *);
LO *func_001C4AF8(SW *, QW);
QW PosLoWorld(LO *);
QW ConvertXfVec(XF *, XF *, QW);
void CalculateVectorPanTilt__FP6VECTORPfT1(QW, float *, float *);
void ResortXfActList(ALO *, XF *);
}

static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

static inline float GLimitLm(LM *plm, float g)
{
    float lo = plm->gMin;
    float hi = plm->gMax;
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}

extern "C" void GetActlaRotationGoal__FP5ACTLAfP7MATRIX3P6VECTOR(ACT2 *pactla)
{
    VECTOR posGoal;
    VECTOR velGoal;
    QW relative;
    if (pactla->ploTarget == 0 && pactla->oidTarget != -1)
        pactla->ploTarget = PloFindSwObject_thunk(&B_003DD490, 0x104, pactla->oidTarget, (LO *)pactla->act.palo);
    /* the point looked at: the act's own place until a target is found (retail holds it in $a1 beside its copy at 0x50) */
    QW pos = pactla->act.pxf->matWorld.row[3];
    QW origin = pos;
    LO *plo = pactla->ploTarget;
    if (plo == 0)
        plo = func_001C4AF8(&B_003DD490, pos);
    float distance;
    if (plo != 0) {
        pos = PosLoWorld(plo);
        relative = VectorSub(pos, origin);
        distance = LaneX(SqrtX(DotProduct(relative, relative)));
    } else {
        distance = D_002A45A8;
    }
    int priority = pactla->sLookat < distance ? pactla->priorityRest : pactla->priorityLookat;
    if (priority != pactla->act.priority) {
        pactla->act.priority = priority;
        ResortXfActList(pactla->act.palo, pactla->act.pxf);
        ACT *pactFirst = pactla->act.pxf->pactFirst;
        if (pactFirst != &pactla->act) {
            CallActvtEntry(pactFirst, &((ACTVT *)pactFirst->vtable)->slot4);
            return;
        }
    }
    if (pactla->sLookat < distance) {
        *(QW *)&posGoal = pactla->posTarget;
        *(QW *)&velGoal = g_2a2dd0;
        pactla->fTracking = 0;
    } else {
        float pan, tilt;
        CalculateVectorPanTilt__FP6VECTORPfT1(ConvertXfVec(0, pactla->act.pxf->pxfParent, relative), &pan, &tilt);
        pan = GLimitLm(&pactla->lmPan, GEvaluateClq(&pactla->clqPan, pan));
        tilt = GLimitLm(&pactla->lmTilt, GEvaluateClq(&pactla->clqTilt, tilt));
        posGoal.x = 0.0f;
        posGoal.y = -tilt;
        posGoal.z = pan;
        QW velocity;
        if (pactla->fTracking)
            velocity = ScaleByReciprocalX(VectorSub(*(QW *)&posGoal, pactla->act.pxf->posGoal), VectorHolderFromMemory(g_2dded0.dt).m_q); // retail: lw rX,off(rY); qmtc2.ni rX
        else
            velocity = g_2a2dd0;
        *(QW *)&velGoal = velocity;
        pactla->fTracking = 1;
    }
    pactla->act.pxf->posGoal = *(QW *)&posGoal;
    pactla->act.pxf->velGoal = *(QW *)&velGoal;
    pactla->act.pxf->sub = 3;
}
