// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "crv.h"
#include "goalpatrol.h"
#include "sw.h"
#include "goal.h"
extern "C" {
float GRandInRange(float, float);
void GoalFollowCrv_SetCrv(GOALFOLLOWCRV *, CRV *, int);
void MeasureCrv(CRV *);
struct LO;
s128 PosLoWorld(LO *plo);
PO *PpoSwFocusBase(SW *);
void SetSoCnstrForce(SO *, int);
void SetSoCnstrTorque(SO *, int);
struct LO;
struct LO *GoalPatrol_PloCurrentNode(struct GOALPATROL *pgoal);
struct GOAL *PushStepGoal(STEP *pstep, s32 type);
struct STEPGUARD;
struct XF;
void SetGuardAim(STEPGUARD *pguard, XF *paim, XF *pxfLookFrom, QW vecLook);
extern SW g_sw;
extern QW g_2a2dd0;
void GoalPatrol_SetState(GOALPATROL *pgoal, int stateNew) {
    int stateOld = pgoal->state;
    if (stateNew != stateOld) {
        switch (stateOld) {
        case GOALPATROLSTATE_Watch:
            SetGuardAim(GOAL_GUARD(pgoal), 0, 0, g_2a2dd0);
            break;
        case GOALPATROLSTATE_Walk:
        case GOALPATROLSTATE_Nil:
            SetSoCnstrForce(GOAL_GUARD(pgoal), 1);
            SetSoCnstrTorque(GOAL_GUARD(pgoal), 1);
            break;
        case GOALPATROLSTATE_React: {
            NOTICE *pnotice = pgoal->pnotice;
            float now = g_2dded0.t;
            GOAL_GUARD(pgoal)->tCooldown = now + GRandInRange(pnotice->low, pnotice->high);
            pgoal->pnotice = 0;
            break; }
        }
        Goal_Pop(&pgoal->pgoalChild);
        pgoal->state = stateNew;
        pgoal->tState = g_2dded0.t;
        switch (stateNew) {
        case GOALPATROLSTATE_Watch: {
            GOALANIM *pwatch = (GOALANIM *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_Anim9E);
            pwatch->ptarget = PpoSwFocusBase(&g_sw);
            pwatch->Activate();
            {
                STEPGUARD *pguard = GOAL_GUARD(pgoal);
                pguard->Slot35(g_2a2dd0);
                pguard = GOAL_GUARD(pgoal);
                pguard->Slot36(g_2a2dd0);
                VECTOR *pvelGoal = (VECTOR *)&GOAL_GUARD(pgoal)->velGoal;
                pvelGoal->z = 0.0f;
                pvelGoal->y = 0.0f;
                pvelGoal->x = 0.0f;
            }
            return; }
        case GOALPATROLSTATE_Walk: {
            CRV *pcrv = (CRV *)GOAL_GUARD(pgoal)->pcrv;
            pcrv->ccv = 2;
            QW *pposStart = &pcrv->apos[0];
            *pposStart = PosLoWorld(GOAL_GUARD(pgoal));
            QW *apos = pcrv->apos;
            apos[1] = PosLoWorld(GoalPatrol_PloCurrentNode(pgoal));
            MeasureCrv(pcrv);
            GOALFOLLOWCRVANIM *pfollow = (GOALFOLLOWCRVANIM *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_FollowCrvAnim);
            GoalFollowCrv_SetCrv(pfollow, pcrv, 0);
            pfollow->field_0x64 = 25.0f;
            pfollow->kind = 8;
            pfollow->field_0x40 = 1;
            pfollow->ptarget = PpoSwFocusBase(&g_sw);
            pfollow->Activate();
            GOAL_GUARD(pgoal)->tCooldown = g_2dded0.t;
            SetSoCnstrForce(GOAL_GUARD(pgoal), 0);
            SetSoCnstrTorque(GOAL_GUARD(pgoal), 0);
            return; }
        case GOALPATROLSTATE_Jump: {
            GOALJUMP *pjump = (GOALJUMP *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_Jump);
            pjump->posTarget = PosLoWorld(GoalPatrol_PloCurrentNode(pgoal));
            pjump->fTrackTarget = 1;
            pjump->Activate();
            return; }
        case GOALPATROLSTATE_React: {
            GOALREACT *preact = (GOALREACT *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_React);
            preact->ptarget = (LO *)GOAL_GUARD(pgoal)->pbasicAlert;
            preact->pxf = (XF *)pgoal->pnotice;
            preact->Activate();
            GOAL_GUARD(pgoal)->tCooldown = 3.4028235e38f;
            return; }
        case GOALPATROLSTATE_Hold: {
            GOALANIM *pwatch = (GOALANIM *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_Anim9E);
            pwatch->ptarget = PpoSwFocusBase(&g_sw);
            pwatch->sgs = 1;
            pwatch->Activate();
            return; }
        case GOALPATROLSTATE_Nil:
            SetSoCnstrForce(GOAL_GUARD(pgoal), 0);
            SetSoCnstrTorque(GOAL_GUARD(pgoal), 0);
            break;
        }
    }
}
}
