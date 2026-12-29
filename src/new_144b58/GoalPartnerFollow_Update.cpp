// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "goals.h"
#include "lm.h"
#include "so.h"
#include "jt.h"
#include "phys.h"
#include "link.h"
#include "sly.h"
#include "murray.h"
#include "bentley.h"

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
STEPGUARD *GoalPartnerFollow_PloFindEnemy(GOALPARTNERFOLLOW *pgoal);
s32 Goal_FHasActiveLinked(GOAL *goal);
int GoalPartnerFollow_FShouldWarp(GOALPARTNERFOLLOW *);
void GoalPartnerFollow_SetState(GOALPARTNERFOLLOW *, int);
struct BASIC;
s32 CidGetBasic(BASIC *pbasic);
s32 GoalPartnerAttackSly_FIdle(struct GOALPARTNERATTACK *pgoal);
s32 GoalPartnerAttackMurray_FIdle(struct GOALPARTNERATTACK *pgoal);
s32 GoalPartnerAttackBentley_FIdle(struct GOALPARTNERATTACK *pgoal);
void GoalPartnerFollow_UpdateFollowCrv(GOALPARTNERFOLLOW *);
void SetAsegaSpeed(ASEGA *, float);
}
int FCheckLm(LM *, float);
extern "C" LM D_002BD330;
extern "C" LM D_002BD338;
extern "C" float g_2bd340;

static inline float GLimit(float g, float lo, float hi)
{
    if (g < lo)
        g = lo;
    else if (hi < g)
        g = hi;
    return g;
}

static inline float SXyBetween(QW first, QW second)
{
    return LaneX(SqrtX(SquaredLengthXy(VectorSub(first, second))));
}

extern "C" void GoalPartnerFollow_Update(GOALPARTNERFOLLOW *pgoal)
{
    Goal_Update(pgoal);
    JT *ploSelf = (JT *)pgoal->pstep;
    LO *ploLeader = pgoal->ploLeader;
    QW posSelf = PosLoWorld(ploSelf);
    QW posLeader = PosLoWorld(ploLeader);
    float sLeader = SXyBetween(posSelf, posLeader);
    LO *ploEnemy = (LO *)GoalPartnerFollow_PloFindEnemy(pgoal);
    float sEnemy;
    if (ploEnemy) {
        QW posEnemy = PosLoWorld(ploEnemy);
        float sToSelf = LaneX(SqrtX(SquaredLength(VectorSub(posEnemy, posSelf))));
        float sToLeader = LaneX(SqrtX(SquaredLength(VectorSub(posEnemy, posLeader))));
        sEnemy = sToLeader <? sToSelf;
    } else {
        sEnemy = 3.402823466e+38f;
    }
    while (!Goal_FHasActiveLinked(pgoal)) {
        int state = pgoal->state;
        switch (state) {
        case GOALPARTNERFOLLOWSTATE_Follow:
            if (GoalPartnerFollow_FShouldWarp(pgoal)) {
                GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Warp);
            } else if (FCheckLm(&D_002BD330, sEnemy)) {
                pgoal->ploTarget = ploEnemy;
                GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Attack);
            }
            break;
        case GOALPARTNERFOLLOWSTATE_Warp:
            if (((JT *)pgoal->pstep)->jmpState == -1)
                GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Follow);
            break;
        case GOALPARTNERFOLLOWSTATE_Attack:
            if (GoalPartnerFollow_FShouldWarp(pgoal)) {
                GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Warp);
            } else if (!FCheckLm(&D_002BD338, sEnemy)) {
                GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Follow);
            } else {
                switch (CidGetBasic(pgoal->pstep)) {
                case CID_MURRAY:
                    if (GoalPartnerAttackMurray_FIdle((GOALPARTNERATTACK *)pgoal->pgoalChild))
                        GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Follow);
                    break;
                case CID_BENTLEY:
                    if (GoalPartnerAttackBentley_FIdle((GOALPARTNERATTACK *)pgoal->pgoalChild))
                        GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Follow);
                    break;
                case CID_SLY:
                    if (GoalPartnerAttackSly_FIdle((GOALPARTNERATTACK *)pgoal->pgoalChild))
                        GoalPartnerFollow_SetState(pgoal, GOALPARTNERFOLLOWSTATE_Follow);
                    break;
                }
            }
            break;
        }
        if (pgoal->state == state)
            break;
    }
    if (pgoal->state != GOALPARTNERFOLLOWSTATE_Follow)
        return;
    PHYS *pphys = pgoal->pstep->pphys;
    LINK *plink = pphys ? pphys->plink : 0;
    PATHZONE *pzone = plink ? plink->zone : 0;
    if (!pzone)
        ((GOALFOLLOWCRV *)pgoal->pgoalChild)->field_0x40 = 1;
    int fFar = g_2bd340 < SXyBetween(pgoal->posHome, posLeader);
    if (fFar)
        GoalPartnerFollow_UpdateFollowCrv(pgoal);
    if (ploSelf->field_0x1030) {
        float uSpeed = GLimit((sLeader - pgoal->dMin) / (pgoal->dMax - pgoal->dMin), 0.0f, 1.0f);
        SetAsegaSpeed((ASEGA *)ploSelf->field_0x1030, (1.0f - uSpeed) * pgoal->svtNear + uSpeed * pgoal->svtFar);
    }
}
