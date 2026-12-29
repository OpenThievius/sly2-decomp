// SPDX-License-Identifier: GPL-3.0-or-later
#include "goalpost.h"
#include "clock.h"
#include "crv.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "goals.h"
#include "goal.h"
extern "C" {
float GRandInRange(float, float);
LO *GoalPostWatch_PloPostSide(GOALPOSTWATCH *);
struct GOAL *PushStepGoal(STEP *pstep, s32 type);
struct LO;
s128 PosLoWorld(LO *plo);
float atan2f(float, float);
struct GUARDHEADING;
void SetGuardHeadingRad(struct GUARDHEADING *pheading, f32 radTarget);
struct STEPGUARD;
struct XF;
void SetGuardAim(STEPGUARD *pguard, XF *paim, XF *pxfLookFrom, QW vecLook);
void GoalFollowCrv_SetCrv(GOALFOLLOWCRV *, CRV *, int);
void MeasureCrv(CRV *);
extern QW g_2a2dd0;
}

/* GoalPostWatch_SetState */
extern "C" void GoalPostWatch_SetState(GOALPOSTWATCH *pgoal, int state)
{
    if (state == pgoal->state)
        return;
    switch (pgoal->state) {
    case 1:
        SetGuardAim(GOAL_GUARD(pgoal), 0, 0, g_2a2dd0);
        break;
    case 3:
        float tNow = g_2dded0.t;
        GOAL_GUARD(pgoal)->tCooldown = tNow + GRandInRange(pgoal->pnotice->low, pgoal->pnotice->high);
        pgoal->pnotice = 0;
        break;
    }
    Goal_Pop(&pgoal->pgoalChild);
    pgoal->state = state;
    pgoal->tState = g_2dded0.t;
    switch (state) {
    case 0: {
        pgoal->ploPost = GoalPostWatch_PloPostSide(pgoal);
        GOALANIM *pturn = (GOALANIM *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_Anim);
        pturn->sgs = 0xB;
        QW posPost = PosLoWorld(pgoal->ploPost);
        QW posGuard = PosLoWorld(GOAL_GUARD(pgoal));
        QW dpos = VectorSub(posPost, posGuard);
        float rad = atan2f(LaneX(RotateWords3(dpos)), LaneX(dpos)) + 3.1415927f;
        SetGuardHeadingRad(&GOAL_GUARD(pgoal)->heading, rad);
        pturn->Activate();
        pgoal->tLimit = 3.4028235e38f;
        break; }
    case 1: {
        GOALANIM *pwatch = (GOALANIM *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_Anim9E);
        pwatch->ptarget = pgoal->ploTarget;
        pwatch->Activate();
        break; }
    case 2: {
        GOALFOLLOWCRVANIM *pfollow = (GOALFOLLOWCRVANIM *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_FollowCrvAnim);
        CRV *pcrv = (CRV *)GOAL_GUARD(pgoal)->pcrv;
        pcrv->ccv = state;
        QW *pposFirst = pcrv->apos;
        *pposFirst = PosLoWorld(GOAL_GUARD(pgoal));
        QW *ppos = pcrv->apos;
        ppos[1] = PosLoWorld(pgoal->ploPost);
        MeasureCrv(pcrv);
        GoalFollowCrv_SetCrv(pfollow, pcrv, 0);
        pfollow->kind = 8;
        pfollow->ptarget = pgoal->ploTarget;
        pfollow->field_0x40 = 1;
        pfollow->Activate();
        break; }
    case 3: {
        GOALREACT *preact = (GOALREACT *)PushStepGoal(GOAL_GUARD(pgoal), GOALCID_React);
        preact->pxf = (XF *)pgoal->pnotice; // the notice goes in the field typed as the reaction's aim transform
        preact->ptarget = pgoal->ploTarget;
        preact->Activate();
        GOAL_GUARD(pgoal)->tCooldown = 3.4028235e38f;
        pgoal->cReact += 1;
        break; }
    }
}
