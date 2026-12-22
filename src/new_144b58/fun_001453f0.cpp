// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "goals.h"
#include "lm.h"
#include "so.h"

struct ASEGA;
/* the fields of GOALPARTNERFOLLOW this method reads that goals.h does not name yet */
struct FOLLOWVIEW {
    u8 unknown_0x0[0x50];
    /* 0x50 */ QW posHome;
    u8 unknown_0x60[0xC];
    /* 0x6C */ float dMin;
    /* 0x70 */ float dMax;
    /* 0x74 */ float svtNear;
    /* 0x78 */ float svtFar;
};
struct RIDE { u8 unknown_0x0[0x10]; void *p10; };
struct RIDELINK { u8 unknown_0x0[0xDC]; RIDE *pride; };
struct FOLLOWERVIEW {
    u8 unknown_0x0[0xE8];
    /* 0xE8 */ RIDELINK *plink;
    u8 unknown_0xEC[0x2DC - 0xEC];
    /* 0x2DC */ int jmpState;
    u8 unknown_0x2E0[0x1030 - 0x2E0];
    /* 0x1030 */ ASEGA *pasega;
};
struct PARTNERVIEW { u8 unknown_0x0[0x40]; int field_0x40; };

extern "C" {
void func_001EEF98(GOALPARTNERFOLLOW *);
QW PosLoWorld(FOLLOWERVIEW *);
FOLLOWERVIEW *GoalPartnerFollow_PloFindEnemy(GOALPARTNERFOLLOW *);
int func_001EF0A8(GOALPARTNERFOLLOW *);
int func_001459C0(GOALPARTNERFOLLOW *);
void func_00145B18(GOALPARTNERFOLLOW *, int);
int CidGetBasic(FOLLOWERVIEW *);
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
    FOLLOWERVIEW *ploSelf = (FOLLOWERVIEW *)pgoal->pstep;
    FOLLOWERVIEW *ploLeader = (FOLLOWERVIEW *)pgoal->ploLeader;
    QW posSelf = PosLoWorld(ploSelf);
    QW posLeader = PosLoWorld(ploLeader);
    float sLeader = SXyBetween(posSelf, posLeader);
    FOLLOWERVIEW *ploEnemy = GoalPartnerFollow_PloFindEnemy(pgoal);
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
                pgoal->ploTarget = (LO *)ploEnemy;
                func_00145B18(pgoal, 2);
            }
            break;
        case 1:
            if (((FOLLOWERVIEW *)pgoal->pstep)->jmpState == -1)
                func_00145B18(pgoal, 0);
            break;
        case 2:
            if (func_001459C0(pgoal)) {
                func_00145B18(pgoal, 1);
            } else if (!FCheckLm__FP2LMf(&D_002BD338, sEnemy)) {
                func_00145B18(pgoal, 0);
            } else {
                switch (CidGetBasic((FOLLOWERVIEW *)pgoal->pstep)) {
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
    RIDELINK *plink = ((FOLLOWERVIEW *)pgoal->pstep)->plink;
    RIDE *pride = plink ? plink->pride : 0;
    void *pv = pride ? pride->p10 : 0;
    if (!pv)
        ((PARTNERVIEW *)pgoal->pgoalChild)->field_0x40 = 1;
    int fFar = g_2bd340 < SXyBetween(((FOLLOWVIEW *)pgoal)->posHome, posLeader);
    if (fFar)
        func_001457A8(pgoal);
    if (ploSelf->pasega) {
        FOLLOWVIEW *pfollow = (FOLLOWVIEW *)pgoal;
        float u = GLimit((sLeader - pfollow->dMin) / (pfollow->dMax - pfollow->dMin), 0.0f, 1.0f);
        SetAsegaSpeed(ploSelf->pasega, (1.0f - u) * pfollow->svtNear + u * pfollow->svtFar);
    }
}
