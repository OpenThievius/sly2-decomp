// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "jt.h"
#include "stepguard.h"
#include "goals.h"
#include "clq.h"
#include "so_sm_api.h"
extern float RO_002A4E30;
extern CLQ RO_002BD300;
extern CLQ RO_002BD310;
extern CLQ RO_002BD320;
static inline float GEvaluateClq(const CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}
extern "C" int FIsGuardInSgs(void *, int);
extern "C" u64 GrfsgsFromSgs(int);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
static inline float Distance(QW pos, QW other)
{
    return LaneX(SqrtX(SquaredLength(VectorSub(pos, other))));
}
extern "C" STEPGUARD *GoalPartnerFollow_PloFindEnemy(GOALPARTNERFOLLOW *pgoal)
{
    STEPGUARD *pguardBest;
    int index = 0;
    float sBest = RO_002A4E30;
    pguardBest = 0;
    PosLoWorld(pgoal->pstep);
    QW pos = PosLoWorld(pgoal->ploLeader);
    u64 grfsgsIgnore = GrfsgsFromSgs(7) | GrfsgsFromSgs(0x10) | GrfsgsFromSgs(0x16) | GrfsgsFromSgs(0x17) | GrfsgsFromSgs(0x2A) | GrfsgsFromSgs(0x2B);
    ALERT *palertSelf = (ALERT *)((JT *)pgoal->pstep)->field_0x1088;
    if (palertSelf->cguard > 0) {
        STEPGUARD **ppguard = palertSelf->apguard;
        for (; index < palertSelf->cguard; index++, ppguard++) {
            STEPGUARD *pguard = *ppguard;
            if ((grfsgsIgnore & pguard->grfsgs) == 0) {
                QW other = PosLoWorld(pguard);
                LO *ploTarget = pgoal->ploTarget;
                float distance = Distance(pos, other);
                if (pguard == ploTarget)
                    distance = GEvaluateClq(&RO_002BD300, distance);
                if (FIsGuardInSgs(pguard, 3) != 0)
                    distance = GEvaluateClq(&RO_002BD320, distance);
                if (distance < sBest) {
                    pguardBest = pguard;
                    sBest = distance;
                }
            }
        }
    }
    ALERT *palert = PalertFind(pgoal->ploLeader);
    if (palert != 0) {
        for (index = 0; index < palert->cguard; index++) {
            STEPGUARD *pguard = palert->apguard[index];
            if ((grfsgsIgnore & pguard->grfsgs) == 0) {
                QW other = PosLoWorld(pguard);
                LO *ploTarget = pgoal->ploTarget;
                float distance = Distance(pos, other);
                distance = GEvaluateClq(&RO_002BD310, distance);
                if (pguard == ploTarget)
                    distance = GEvaluateClq(&RO_002BD300, distance);
                if (FIsGuardInSgs(pguard, 3) != 0)
                    distance = GEvaluateClq(&RO_002BD320, distance);
                if (distance < sBest) {
                    pguardBest = pguard;
                    sBest = distance;
                }
            }
        }
    }
    return pguardBest;
}
