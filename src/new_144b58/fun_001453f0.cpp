// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "goals.h"
#include "lm.h"
#include "so.h"
#include "jt.h"
#include "phys.h"
#include "link.h"


extern "C" {
void func_001EEF98(GOALPARTNERFOLLOW *);
QW PosLoWorld(LO *);
LO *GoalPartnerFollow_PloFindEnemy(GOALPARTNERFOLLOW *);
int func_001EF0A8(GOALPARTNERFOLLOW *);
int func_001459C0(GOALPARTNERFOLLOW *);
void func_00145B18(GOALPARTNERFOLLOW *, int);
int CidGetBasic(LO *);
int GoalPartnerAttackSly_FIdle(void *);
int GoalPartnerAttackMurray_FIdle(void *);
int GoalPartnerAttackBentley_FIdle(void *);
void func_001457A8(GOALPARTNERFOLLOW *);
void SetAsegaSpeed(ASEGA *, float);
int FCheckLm__FP2LMf(LM *, float);
}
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

extern "C" void func_001453F0(GOALPARTNERFOLLOW *pgoal)
{
    func_001EEF98(pgoal);
    JT *ploSelf = (JT *)pgoal->pstep;
    LO *ploLeader = pgoal->ploLeader;
    QW posSelf = PosLoWorld(ploSelf);
    QW posLeader = PosLoWorld(ploLeader);
    float sLeader = SXyBetween(posSelf, posLeader);
    LO *ploEnemy = GoalPartnerFollow_PloFindEnemy(pgoal);
    float sEnemy;
    if (ploEnemy) {
        QW posEnemy = PosLoWorld(ploEnemy);
        QW lengthSelf = SquaredLength(VectorSub(posEnemy, posSelf));
        QW lengthLeader = SquaredLength(VectorSub(posEnemy, posLeader));
        QW sSelf = SqrtX(lengthSelf);
        QW sFromLeader = SqrtX(lengthLeader);
        float sToSelf = LaneX(sSelf);
        float sToLeader = LaneX(sFromLeader);
        sEnemy = sToLeader <? sToSelf;
    } else {
        sEnemy = 3.402823466e+38f;
    }
    while (!func_001EF0A8(pgoal)) {
        int state = pgoal->state;
        switch (state) {
        case 0:
            if (func_001459C0(pgoal)) {
                func_00145B18(pgoal, 1);
            } else if (FCheckLm__FP2LMf(&D_002BD330, sEnemy)) {
                pgoal->ploTarget = ploEnemy;
                func_00145B18(pgoal, 2);
            }
            break;
        case 1:
            if (((JT *)pgoal->pstep)->jmpState == -1)
                func_00145B18(pgoal, 0);
            break;
        case 2:
            if (func_001459C0(pgoal)) {
                func_00145B18(pgoal, 1);
            } else if (!FCheckLm__FP2LMf(&D_002BD338, sEnemy)) {
                func_00145B18(pgoal, 0);
            } else {
                switch (CidGetBasic(pgoal->pstep)) {
                case 0x36:
                    if (GoalPartnerAttackMurray_FIdle(pgoal->pgoalChild))
                        func_00145B18(pgoal, 0);
                    break;
                case 0x37:
                    if (GoalPartnerAttackBentley_FIdle(pgoal->pgoalChild))
                        func_00145B18(pgoal, 0);
                    break;
                case 0x35:
                    if (GoalPartnerAttackSly_FIdle(pgoal->pgoalChild))
                        func_00145B18(pgoal, 0);
                    break;
                }
            }
            break;
        }
        if (pgoal->state == state)
            break;
    }
    if (pgoal->state != 0)
        return;
    PHYS *pphys = pgoal->pstep->pphys;
    LINK *plink = pphys ? pphys->plink : 0;
    PATHZONE *pzone = plink ? plink->zone : 0;
    if (!pzone)
        ((GOALFOLLOWCRV *)pgoal->pgoalChild)->field_0x40 = 1;
    int fFar = g_2bd340 < SXyBetween(pgoal->posHome, posLeader);
    if (fFar)
        func_001457A8(pgoal);
    if (ploSelf->field_0x1030) {
        float u = GLimit((sLeader - pgoal->dMin) / (pgoal->dMax - pgoal->dMin), 0.0f, 1.0f);
        SetAsegaSpeed((ASEGA *)ploSelf->field_0x1030, (1.0f - u) * pgoal->svtNear + u * pgoal->svtFar);
    }
}
