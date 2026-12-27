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
extern "C" GOAL *func_00205438(STEPGUARD *pguard, int classId);
extern "C" void func_0020AC28(STEPGUARD *pguard, XF *paim, void *pxfLookFrom, QW vecLook);
extern "C" void func_001EF038(GOAL *goal);
extern "C" void func_00175488(GOALREACT *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    if (pgoal->state == 0) {
        UnsubscribeLoObject(pgoal->ptarget, pgoal->pstep);
        pgoal->ptarget = 0;
        func_0020AC28(GOAL_GUARD(pgoal), 0, 0, g_2a2dd0);
    }
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    switch (state) {
    case 0: {
        SubscribeLoObject(pgoal->ptarget, pgoal->pstep);
        GOALTRACK *ptrack = (GOALTRACK *)func_00205438(GOAL_GUARD(pgoal), GOALCID_Track);
        ptrack->ptarget = pgoal->ptarget;
        ptrack->panimref = *(ANIMREF **)&pgoal->pxf->posGoal;
        if (pgoal->pxf->pxfParent != 0) {
            MATRIX4 pose;
            void *pvPose = pgoal->ptarget->Slot32(&pose);
            func_0020AC28(GOAL_GUARD(pgoal), pgoal->pxf, pvPose, pose.row[3]);
        }
        ptrack->Activate();
        break;
    }
    case 1: {
        GOALANIM *panim = (GOALANIM *)func_00205438(GOAL_GUARD(pgoal), GOALCID_Anim);
        panim->sgs = 4;
        panim->ptarget = pgoal->ptarget;
        panim->Activate();
        break;
    }
    case -1:
        func_001EF038(pgoal);
        break;
    }
}
