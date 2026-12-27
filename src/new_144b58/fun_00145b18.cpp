// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "clock.h"
#include "po.h"

struct STEP;

extern "C" {
void Goal_Pop(GOAL **ppgoal);
void WarpJtToPoint(STEP *pjt, QW pos);
GOAL *func_00205438(STEP *pstep, int type);
int FIsBasicDerivedFrom(LO *plo, int index);
float GRandInRange(float min, float max);
void func_001457A8(GOALPARTNERFOLLOW *pgoal);
int CidGetBasic(STEP *pstep);
}

extern "C" void func_00145B18(GOALPARTNERFOLLOW *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    switch (state) {
    case GOALPARTNERFOLLOWSTATE_Follow: {
        GOALFOLLOWCRVVJOY *pgoalLook = (GOALFOLLOWCRVVJOY *)func_00205438(pgoal->pstep, GOALCID_FollowCrvVjoy);
        if (FIsBasicDerivedFrom(pgoal->ploLeader, CID_PO) != 0) {
            pgoalLook->pjoy = ((PO *)pgoal->ploLeader)->pjoy;
            pgoalLook->grfbtnCopy = 8;
            pgoalLook->tDelay = GRandInRange(0.1f, 0.3f);
        }
        func_001457A8(pgoal);
        pgoalLook->Activate();
        break;
    }
    case GOALPARTNERFOLLOWSTATE_Warp:
        WarpJtToPoint(pgoal->pstep, pgoal->posWarp);
        break;
    case GOALPARTNERFOLLOWSTATE_Attack: {
        switch (CidGetBasic(pgoal->pstep)) {
        case 0x36: {
            GOALPARTNERATTACK *pgoalAttack = (GOALPARTNERATTACK *)func_00205438(pgoal->pstep, GOALCID_PartnerAttackMurray);
            pgoalAttack->ploTarget = pgoal->ploTarget;
            pgoalAttack->Activate();
            break;
        }
        case 0x37: {
            GOALPARTNERATTACK *pgoalAttack = (GOALPARTNERATTACK *)func_00205438(pgoal->pstep, GOALCID_PartnerAttackBentley);
            pgoalAttack->ploTarget = pgoal->ploTarget;
            pgoalAttack->Activate();
            break;
        }
        case 0x35: {
            GOALPARTNERATTACK *pgoalAttack = (GOALPARTNERATTACK *)func_00205438(pgoal->pstep, GOALCID_PartnerAttackSly);
            pgoalAttack->ploTarget = pgoal->ploTarget;
            pgoalAttack->Activate();
            break;
        }
        }
        break;
    }
    }
}
