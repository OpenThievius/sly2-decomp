// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "clq.h"
#include "lm.h"
#include "stepguard.h"
#include "goals.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
QW PosLoWorld(LO *);
float GRandInRange(float, float);
void FindClosestPointOnLine(QW, QW, QW, QW *, float *, float *);
extern LM D_002BE710;
extern CLQ D_002BE720;
extern CLQ D_002BE730;
extern LM D_002BE740;
}

static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

static inline float GLimit(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

static inline float SBetween(QW posA, QW posB)
{
    return LaneXInGeneralRegister(SqrtX(SquaredLength(VectorSub(posA, posB))));
}

extern "C" void func_0017B9C0(GOALB2 *pgoal)
{
    QW posGuard, posCandidate;
    float tNow = g_2dded0.t;
    if (tNow < pgoal->tPickNext)
        return;
    posCandidate = VectorZero();
    LO *ploCandidate = 0;
    pgoal->tPickNext = tNow + GRandInRange(D_002BE710.gMin, D_002BE710.gMax);
    posGuard = PosLoWorld(pgoal->pstep);
    float sBest = 3.402823466e+38f;
    for (int i = 0; i < GOAL_GUARD(pgoal)->cploCandidate; i++) {
        LO *plo = GOAL_GUARD(pgoal)->aploCandidate[i];
        if ((int)(plo->grfo >> 60) & 1) {
            QW pos = PosLoWorld(plo);
            float s = SBetween(posGuard, pos);
            if (plo == pgoal->ploCandidate)
                s = GEvaluateClq(&D_002BE720, s);
            for (int j = 0; j < GOAL_GUARD(pgoal)->cploBlocker; j++) {
                float u, sBlocker;
                FindClosestPointOnLine(PosLoWorld(GOAL_GUARD(pgoal)->aploBlocker[j]), posGuard, pos, 0, &u, &sBlocker);
                if (u < 0.0f || 1.0f < u)
                    continue;
                s += GLimit(GEvaluateClq(&D_002BE730, sBlocker), D_002BE740.gMin, D_002BE740.gMax);
            }
            if (s < sBest) {
                posCandidate = pos;
                sBest = s;
                ploCandidate = plo;
            }
        }
    }
    pgoal->ploCandidate = ploCandidate;
    float sBlockerBest = 800.0f;
    LO *ploBlocker = 0;
    for (int k = 0; k < GOAL_GUARD(pgoal)->cploBlocker; k++) {
        LO *plo = GOAL_GUARD(pgoal)->aploBlocker[k];
        QW pos = PosLoWorld(plo);
        float s = SBetween(pos, posGuard);
        if (sBlockerBest < s)
            continue;
        if (ploCandidate) {
            float u, sLine;
            FindClosestPointOnLine(pos, posGuard, posCandidate, 0, &u, &sLine);
            if (u < 0.0f || 1.0f < u || 500.0f < sLine)
                continue;
        }
        ploBlocker = plo;
        sBlockerBest = s;
    }
    pgoal->ploBlocker = ploBlocker;
    pgoal->ppick = ploBlocker ? ploBlocker : pgoal->ploCandidate;
}
