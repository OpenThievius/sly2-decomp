// SPDX-License-Identifier: GPL-3.0-or-later
#include "goalpatrol.h"
#include "sw.h"
extern "C" {
s32 FGoalAnimDone(struct GOALANIM *goal);
s32 FGoalReactDone(struct GOALREACT *goal);
s32 GoalFollowCrv_FAtEnd(GOALFOLLOWCRV *pgoal);
PO *PpoSwFocusBase(SW *);
struct NOTICE;
struct STEPGUARD;
struct PO;
NOTICE *PsenseFindNotice(STEPGUARD *pguard, PO *ptarget, void *pknowledge);
int GoalPatrol_FShouldJump(GOALPATROL *);
void GoalPatrol_UpdateLookAt(GOALPATROL *);
int GoalPatrol_InodeChooseTarget(GOALPATROL *);
void GoalPatrol_StepNode(GOALPATROL *);
void GoalPatrol_SetState(GOALPATROL *, int);
struct GOAL;
s32 Goal_FHasActiveLinked(GOAL *goal);
int func_00209098(STEPGUARD *);
extern SW g_sw;
}
extern "C" void GoalPatrol_Update(GOALPATROL *pgoal)
{
    Goal_Update(pgoal);
    GoalPatrol_UpdateLookAt(pgoal);
    while (Goal_FHasActiveLinked(pgoal) == 0) {
        unsigned int state = pgoal->state;
        switch (state) {
        case GOALPATROLSTATE_Watch:
            if (func_00209098(GOAL_GUARD(pgoal)) != 0) {
                GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Hold);
                break;
            }
            if (GoalPatrol_FShouldJump(pgoal) != 0) {
                GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Jump);
                break;
            }
            {
                int inodeTarget = GoalPatrol_InodeChooseTarget(pgoal);
                pgoal->inodeTarget = inodeTarget;
                if (inodeTarget == pgoal->inodeCur) {
                    NOTICE *pnotice = PsenseFindNotice(GOAL_GUARD(pgoal), PpoSwFocusBase(&g_sw), 0);
                    pgoal->pnotice = pnotice;
                    if (pnotice != 0)
                        GoalPatrol_SetState(pgoal, GOALPATROLSTATE_React);
                } else {
                    GoalPatrol_StepNode(pgoal);
                }
            }
            break;
        case GOALPATROLSTATE_Walk:
            if (func_00209098(GOAL_GUARD(pgoal)) != 0) {
                GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Hold);
                break;
            }
            if (GoalPatrol_FShouldJump(pgoal) != 0) {
                GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Jump);
                break;
            }
            if (GoalFollowCrv_FAtEnd((GOALFOLLOWCRV *)pgoal->pgoalChild) != 0) {
                GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Watch);
                break;
            }
            PsenseFindNotice(GOAL_GUARD(pgoal), PpoSwFocusBase(&g_sw), 0);
            break;
        case GOALPATROLSTATE_Jump:
            if (func_00209098(GOAL_GUARD(pgoal)) != 0) {
                GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Hold);
                break;
            }
            if (FGoalAnimDone((GOALANIM *)pgoal->pgoalChild) != 0)
                GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Watch);
            break;
        case GOALPATROLSTATE_React:
            if (func_00209098(GOAL_GUARD(pgoal)) != 0) {
                GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Hold);
                break;
            }
            if (FGoalReactDone((GOALREACT *)pgoal->pgoalChild) != 0)
                GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Watch);
            break;
        case GOALPATROLSTATE_Hold:
            if (func_00209098(GOAL_GUARD(pgoal)) == 0)
                GoalPatrol_SetState(pgoal, GOALPATROLSTATE_Watch);
            break;
        }
        if (state == pgoal->state)
            break;
    }
}
