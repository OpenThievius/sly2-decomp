// SPDX-License-Identifier: GPL-3.0-or-later
#include "goalpatrol.h"
#include "sw.h"
extern "C" {
int FGoalAnimDone(GOAL *);
int FGoalReactDone(GOAL *);
s32 GoalFollowCrv_FAtEnd(GOALFOLLOWCRV *pgoal);
PO *PpoSwFocusBase(SW *);
struct NOTICE;
struct STEPGUARD;
struct PO;
NOTICE *PsenseFindNotice(STEPGUARD *pguard, PO *ptarget, void *pknowledge);
int func_0014A478(GOALPATROL *);
void func_0014A4D0(GOALPATROL *);
int func_0014AA30(GOALPATROL *);
void func_0014AD70(GOALPATROL *);
void func_0014AE38(GOALPATROL *, int);
void func_001EEF98(GOALPATROL *);
struct GOAL;
s32 func_001EF0A8(GOAL *goal);
int func_00209098(STEPGUARD *);
extern SW B_003DD490;
}
void func_0014A2A0(GOALPATROL *pgoal)
{
    func_001EEF98(pgoal);
    func_0014A4D0(pgoal);
    while (func_001EF0A8(pgoal) == 0) {
        unsigned int state = pgoal->state;
        switch (state) {
        case GOALPATROLSTATE_Watch:
            if (func_00209098(GOAL_GUARD(pgoal)) != 0) {
                func_0014AE38(pgoal, GOALPATROLSTATE_Hold);
                break;
            }
            if (func_0014A478(pgoal) != 0) {
                func_0014AE38(pgoal, GOALPATROLSTATE_Jump);
                break;
            }
            {
                int inodeTarget = func_0014AA30(pgoal);
                pgoal->inodeTarget = inodeTarget;
                if (inodeTarget == pgoal->inodeCur) {
                    NOTICE *pnotice = PsenseFindNotice(GOAL_GUARD(pgoal), PpoSwFocusBase(&B_003DD490), 0);
                    pgoal->pnotice = pnotice;
                    if (pnotice != 0)
                        func_0014AE38(pgoal, GOALPATROLSTATE_React);
                } else {
                    func_0014AD70(pgoal);
                }
            }
            break;
        case GOALPATROLSTATE_Walk:
            if (func_00209098(GOAL_GUARD(pgoal)) != 0) {
                func_0014AE38(pgoal, GOALPATROLSTATE_Hold);
                break;
            }
            if (func_0014A478(pgoal) != 0) {
                func_0014AE38(pgoal, GOALPATROLSTATE_Jump);
                break;
            }
            if (GoalFollowCrv_FAtEnd((GOALFOLLOWCRV *)pgoal->pgoalChild) != 0) {
                func_0014AE38(pgoal, GOALPATROLSTATE_Watch);
                break;
            }
            PsenseFindNotice(GOAL_GUARD(pgoal), PpoSwFocusBase(&B_003DD490), 0);
            break;
        case GOALPATROLSTATE_Jump:
            if (func_00209098(GOAL_GUARD(pgoal)) != 0) {
                func_0014AE38(pgoal, GOALPATROLSTATE_Hold);
                break;
            }
            if (FGoalAnimDone(pgoal->pgoalChild) != 0)
                func_0014AE38(pgoal, GOALPATROLSTATE_Watch);
            break;
        case GOALPATROLSTATE_React:
            if (func_00209098(GOAL_GUARD(pgoal)) != 0) {
                func_0014AE38(pgoal, GOALPATROLSTATE_Hold);
                break;
            }
            if (FGoalReactDone(pgoal->pgoalChild) != 0)
                func_0014AE38(pgoal, GOALPATROLSTATE_Watch);
            break;
        case GOALPATROLSTATE_Hold:
            if (func_00209098(GOAL_GUARD(pgoal)) == 0)
                func_0014AE38(pgoal, GOALPATROLSTATE_Watch);
            break;
        }
        if (state == pgoal->state)
            break;
    }
}
