// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "clock.h"
#include "goals.h"
#include "sly2.h"
#include "xf.h"

extern "C" QW g_2a2dd0;
struct BASIC;
extern "C" void UnsubscribeLoObject(BASIC *plo, BASIC *ploTarget);
struct BASIC;
extern "C" void SubscribeLoObject(BASIC *plo, BASIC *ploTarget);
extern "C" void Goal_Pop(GOAL **ppgoal);
extern "C" struct GOAL *PushStepGoal(struct STEP *pstep, s32 type);
extern "C" void SetGuardAim(STEPGUARD *pguard, XF *paim, XF *pxfLookFrom, QW vecLook);
extern "C" void Goal_MarkInactive(GOAL *goal);
extern "C" void GoalReact_SetState(GOALREACT *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    if (pgoal->state == 0) {
        UnsubscribeLoObject(pgoal->ptarget, pgoal->pstep);
        pgoal->ptarget = 0;
        SetGuardAim(GOAL_GUARD(pgoal), 0, 0, g_2a2dd0);
    }
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    switch (state) {
    case 0: {
        SubscribeLoObject(pgoal->ptarget, pgoal->pstep);
        GOALTRACK *ptrack = (GOALTRACK *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_Track);
        ptrack->ptarget = pgoal->ptarget;
        ptrack->panimref = *(ANIMREF **)&pgoal->pxf->posGoal;
        if (pgoal->pxf->pxfParent != 0) {
            MATRIX4 pose;
            void *pvPose = pgoal->ptarget->Slot32(&pose);
            SetGuardAim(GOAL_GUARD(pgoal), pgoal->pxf, (XF *)pvPose, pose.row[3]);
        }
        ptrack->Activate();
        break;
    }
    case 1: {
        GOALANIM *panim = (GOALANIM *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_Anim);
        panim->sgs = 4;
        panim->ptarget = pgoal->ptarget;
        panim->Activate();
        break;
    }
    case -1:
        Goal_MarkInactive(pgoal);
        break;
    }
}
