// SPDX-License-Identifier: GPL-3.0-or-later
#include "clq.h"
#include "joy.h"
#include "jt.h"
#include "ps2inline.h"
#include "sly2.h"
#include "stepguard.h"
#include "vu0inline.h"
#include "vectorops.h"

extern "C" {
QW PosLoWorld(LO *plo);
QW SetVectorCylind__FP6VECTORfff(float rad, float sXY, float sZ);
extern CLQ D_FLT_002BD280;
extern CLQ D_FLT_002BD290;
extern CLQ D_FLT_002BD2A0;
extern CLQ D_FLT_002BD2B0;
extern LM g_2bbb60;
}

static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

static inline float GLimitLm(LM *plm, float g)
{
    float gMin = plm->gMin;
    float gMax = plm->gMax;
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

/* Scores a guard for the player's focus: its horizontal distance, a bonus for the guard already in focus and one for the stick's direction (the
   lowest score wins); *pdz gets the height difference with the focus bonus */
extern "C" void GetJtFocusScore(JT *pjt, STEPGUARD *pguard, STEPGUARD **ppguardFocus, float *pscore, float *pdz)
{
    float dzBonus = 0.0f;
    QW posJt = PosLoWorld(pjt);
    VectorHolder dpos;
    dpos = DisplacementHolder(PosLoWorld(pguard), posJt);
    float scoreBonus = 0.0f;
    float dist = LaneXMoved(SqrtX(SquaredLengthXy(dpos.m_q)));
    float dz = LaneZInGeneralRegister(dpos.m_q);
    if (pjt == (void *)*ppguardFocus) {
        scoreBonus = GEvaluateClq(&D_FLT_002BD280, dist);
        dzBonus = GEvaluateClq(&D_FLT_002BD290, dz);
    }
    JOY *pjoy = pjt->pjoy;
    if (pjoy != 0 && dist > 0.0001f) {
        QW stick = SetVectorCylind__FP6VECTORfff(pjoy->radStick, pjoy->uStick, 0.0f);
        float along = LaneXMoved(DotProduct(stick, dpos.m_q)) / dist;
        scoreBonus += GLimitLm(&g_2bbb60, GEvaluateClq(&D_FLT_002BD2A0, along)) * GEvaluateClq(&D_FLT_002BD2B0, dist);
    }
    dist += scoreBonus;
    dz += dzBonus;
    if (pscore != 0)
        *pscore = dist;
    if (pdz != 0)
        *pdz = dz;
}
