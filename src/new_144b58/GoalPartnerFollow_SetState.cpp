// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "clock.h"
#include "po.h"
#include "joy.h"
#include "sly.h"
#include "murray.h"
#include "bentley.h"
#include "goal.h"

struct STEP;

extern "C" {
void WarpJtToPoint(JT *pjt, QW pos);
struct GOAL *PushStepGoal(struct STEP *pstep, s32 type);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
float GRandInRange(float min, float max);
void GoalPartnerFollow_UpdateFollowCrv(GOALPARTNERFOLLOW *pgoal);
struct BASIC;
s32 CidGetBasic(BASIC *pbasic);
}

extern "C" void GoalPartnerFollow_SetState(GOALPARTNERFOLLOW *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    switch (state) {
    case GOALPARTNERFOLLOWSTATE_Follow: {
        GOALFOLLOWCRVVJOY *pgoalLook = (GOALFOLLOWCRVVJOY *)PushStepGoal(pgoal->pstep, GOALCID_FollowCrvVjoy);
        if (FIsBasicDerivedFrom(pgoal->ploLeader, CID_PO) != 0) {
            pgoalLook->pjoy = ((PO *)pgoal->ploLeader)->pjoy;
            pgoalLook->grfbtnCopy = JOYBTN_R1;
            pgoalLook->tDelay = GRandInRange(0.1f, 0.3f);
        }
        GoalPartnerFollow_UpdateFollowCrv(pgoal);
        pgoalLook->Activate();
        break;
    }
    case GOALPARTNERFOLLOWSTATE_Warp:
        WarpJtToPoint((JT *)pgoal->pstep, pgoal->posWarp);
        break;
    case GOALPARTNERFOLLOWSTATE_Attack: {
        switch (CidGetBasic(pgoal->pstep)) {
        case CID_MURRAY: {
            GOALPARTNERATTACK *pgoalAttack = (GOALPARTNERATTACK *)PushStepGoal(pgoal->pstep, GOALCID_PartnerAttackMurray);
            pgoalAttack->ploTarget = pgoal->ploTarget;
            pgoalAttack->Activate();
            break;
        }
        case CID_BENTLEY: {
            GOALPARTNERATTACK *pgoalAttack = (GOALPARTNERATTACK *)PushStepGoal(pgoal->pstep, GOALCID_PartnerAttackBentley);
            pgoalAttack->ploTarget = pgoal->ploTarget;
            pgoalAttack->Activate();
            break;
        }
        case CID_SLY: {
            GOALPARTNERATTACK *pgoalAttack = (GOALPARTNERATTACK *)PushStepGoal(pgoal->pstep, GOALCID_PartnerAttackSly);
            pgoalAttack->ploTarget = pgoal->ploTarget;
            pgoalAttack->Activate();
            break;
        }
        }
        break;
    }
    }
}
