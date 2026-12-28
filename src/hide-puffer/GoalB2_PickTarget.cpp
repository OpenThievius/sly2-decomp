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
struct LO;
s128 PosLoWorld(LO *plo);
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

static inline float DistanceBetween(QW posA, QW posB)
{
    return LaneXInGeneralRegister(SqrtX(SquaredLength(VectorSub(posA, posB))));
}

extern "C" void GoalB2_PickTarget(GOALB2 *pgoal)
{
    QW posGuard, posCandidate;
    float tNow = g_2dded0.t;
    if (tNow < pgoal->tPickNext)
        return;
    posCandidate = VectorZero();
    LO *ploCandidate = 0;
    pgoal->tPickNext = tNow + GRandInRange(D_002BE710.gMin, D_002BE710.gMax);
    posGuard = PosLoWorld(pgoal->pstep);
    float scoreBest = 3.4028235e38f;
    for (int i = 0; i < GOAL_GUARD(pgoal)->cploCandidate; i++) {
        LO *plo = GOAL_GUARD(pgoal)->aploCandidate[i];
        if ((int)(plo->grfo >> 60) & 1) {
            QW pos = PosLoWorld(plo);
            float score = DistanceBetween(posGuard, pos);
            if (plo == pgoal->ploCandidate)
                score = GEvaluateClq(&D_002BE720, score);
            for (int j = 0; j < GOAL_GUARD(pgoal)->cploBlocker; j++) {
                float u, distLine;
                FindClosestPointOnLine(PosLoWorld(GOAL_GUARD(pgoal)->aploBlocker[j]), posGuard, pos, 0, &u, &distLine);
                if (u < 0.0f || u > 1.0f)
                    continue;
                score += GLimit(GEvaluateClq(&D_002BE730, distLine), D_002BE740.gMin, D_002BE740.gMax);
            }
            if (score < scoreBest) {
                posCandidate = pos;
                scoreBest = score;
                ploCandidate = plo;
            }
        }
    }
    pgoal->ploCandidate = ploCandidate;
    float distanceBest = 800.0f;
    LO *ploBlocker = 0;
    for (int i = 0; i < GOAL_GUARD(pgoal)->cploBlocker; i++) {
        LO *plo = GOAL_GUARD(pgoal)->aploBlocker[i];
        QW pos = PosLoWorld(plo);
        float distance = DistanceBetween(pos, posGuard);
        if (distanceBest < distance)
            continue;
        if (ploCandidate) {
            float u, distLine;
            FindClosestPointOnLine(pos, posGuard, posCandidate, 0, &u, &distLine);
            if (u < 0.0f || u > 1.0f || distLine > 500.0f)
                continue;
        }
        ploBlocker = plo;
        distanceBest = distance;
    }
    pgoal->ploBlocker = ploBlocker;
    pgoal->ppick = ploBlocker ? ploBlocker : pgoal->ploCandidate;
}
