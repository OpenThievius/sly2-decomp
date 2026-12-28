// SPDX-License-Identifier: GPL-3.0-or-later
#include "goalpost.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern int g_2bdc50;
extern const float g_2a5130;

extern "C" POSTPAIR *GoalPostRun_PpostChoose(GOALPOSTRUN *pgoal)
{
    QW posTarget = PosLoWorld(pgoal->ptarget);
    float sBest = g_2a5130;
    POSTPAIR *ppostBest = 0;
    for (int ipost = 0; ipost < ((STEPGUARDPOSTS *)pgoal->pstep)->cpost; ipost++) {
        POSTPAIR *ppost = &((STEPGUARDPOSTS *)pgoal->pstep)->apost[ipost];
        if (g_2bdc50 || !ppost->used) {
            QW posA = PosLoWorld(ppost->ploA);
            QW posB = PosLoWorld(ppost->ploB);
            QW offsetA = VectorSub(posA, posTarget);
            QW offsetB = VectorSub(posB, posTarget);
            QW squareA = DotProduct(offsetA, offsetA);
            QW squareB = DotProduct(offsetB, offsetB);
            QW rootA = SqrtX(squareA);
            QW rootB = SqrtX(squareB);
            float sA = LaneX(rootA);
            float sB = LaneX(rootB);
            float sNearer = sA < sB ? sA : sB;
            if (sBest < sNearer) {
                sBest = sNearer;
                ppostBest = ppost;
            }
        }
    }
    return ppostBest;
}
