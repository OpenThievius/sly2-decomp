// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "clock.h"
#include "goals.h"
#include "sly2.h"
#include "goalcmd.h"
#include "goal.h"
extern "C" {
float GRandInRange(float, float);
void SetGuardScript(GOAL *, void *, int, int);
void SetSearchGoal(GOALSEARCH *, GOAL *);
struct GOAL *PushStepGoal(struct STEP *pstep, s32 type);
void SetGuardAlertObject(struct STEPGUARD *pguard, struct BASIC *pbasicAlert);
extern float g_lmGoalRetryDelay[2];
void GoalBrain_SetCommand(GOALBRAIN *goal, GOALCMD *pcmd) {
    if (!GoalBrain_FCmdEqual(pcmd, &goal->cmd)) {
        Goal_Pop(&goal->pgoalChild);
        goal->cmd = *pcmd;
        goal->tCommand = g_2dded0.t;
        int fReleaseAlert = 0;
        switch (pcmd->type) {
        case GOALCMDK_Script: {
            fReleaseAlert = 1;
            GOAL *script = PushStepGoal(GOAL_GUARD(goal), GOALCID_Script);
            SetGuardScript(script, pcmd->args.arg, 1, 0);
            script->Activate();
            break;
        }
        case GOALCMDK_Idle: {
            fReleaseAlert = 1;
            GOAL *idle = PushStepGoal(GOAL_GUARD(goal), GOALCID_Idle);
            idle->Activate();
            break;
        }
        case GOALCMDK_Anim: {
            GOALANIM *anim = (GOALANIM *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Anim);
            anim->sgs = 0xB;
            anim->ptarget = (LO *)pcmd->args.arg;
            anim->Activate();
            break;
        }
        case GOALCMDK_Notice: {
            GOALNOTICE *notice = (GOALNOTICE *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Notice);
            notice->ptarget = (LO *)pcmd->args.arg;
            notice->Activate();
            break;
        }
        case GOALCMDK_Search: {
            fReleaseAlert = 1;
            GOALSEARCH *search = (GOALSEARCH *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Search);
            SetSearchGoal(search, (GOAL *)pcmd->args.arg);
            search->Activate();
            break;
        }
        case GOALCMDK_HitA1: {
            GOALHIT *hit = (GOALHIT *)PushStepGoal(GOAL_GUARD(goal), GOALCID_HitA1);
            hit->args = pcmd->args;
            hit->Activate();
            break;
        }
        case GOALCMDK_HitA2: {
            GOALHIT *hit = (GOALHIT *)PushStepGoal(GOAL_GUARD(goal), GOALCID_HitA2);
            hit->args = pcmd->args;
            hit->Activate();
            break;
        }
        case GOALCMDK_HitA3: {
            GOALHIT *hit = (GOALHIT *)PushStepGoal(GOAL_GUARD(goal), GOALCID_HitA3);
            hit->args = pcmd->args;
            hit->Activate();
            fReleaseAlert = 1;
            break;
        }
        case GOALCMDK_Flinch: {
            GOAL *flinch = PushStepGoal(GOAL_GUARD(goal), GOALCID_Flinch);
            flinch->Activate();
            break;
        }
        case GOALCMDK_B0: {
            GOALB0 *goalB0 = (GOALB0 *)PushStepGoal(GOAL_GUARD(goal), GOALCID_B0);
            goalB0->phitter = (void *)goal->cmd.args.arg;
            goalB0->Activate();
            break;
        }
        case GOALCMDK_Grab: {
            GOALGRAB *grab = (GOALGRAB *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Grab);
            grab->psoHeld = (SO *)pcmd->args.arg;
            grab->Activate();
            break;
        }
        case GOALCMDK_B2: {
            GOAL *goalB2 = PushStepGoal(GOAL_GUARD(goal), GOALCID_B2);
            goalB2->Activate();
            break;
        }
        case GOALCMDK_AnimB4: {
            GOALANIM *anim = (GOALANIM *)PushStepGoal(GOAL_GUARD(goal), GOALCID_AnimB4);
            anim->ptarget = (LO *)pcmd->args.arg;
            anim->Activate();
            break;
        }
        case GOALCMDK_AnimB6: {
            GOALANIM *anim = (GOALANIM *)PushStepGoal(GOAL_GUARD(goal), GOALCID_AnimB6);
            anim->ptarget = (LO *)pcmd->args.arg;
            anim->Activate();
            break;
        }
        case GOALCMDK_AnimAE: {
            GOALANIM *anim = (GOALANIM *)PushStepGoal(GOAL_GUARD(goal), GOALCID_AnimAE);
            anim->ptarget = ((ZONEGUARD *)goal->pstep)->ploCommand;
            anim->Activate();
            break;
        }
        case GOALCMDK_GotoTarget: {
            fReleaseAlert = 1;
            GOALGOTOTARGET *gotoTarget = (GOALGOTOTARGET *)PushStepGoal(GOAL_GUARD(goal), GOALCID_GotoTarget);
            gotoTarget->ptarget = GOAL_GUARD(goal)->ptargetGoto;
            gotoTarget->offset = GOAL_GUARD(goal)->posGoto;
            gotoTarget->Activate();
            break;
        }
        case GOALCMDK_Anim9E: {
            GOALANIM *anim = (GOALANIM *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Anim9E);
            anim->sgs = 0x1A;
            anim->ptarget = (LO *)pcmd->args.arg;
            anim->Activate();
            float now = g_2dded0.t;
            goal->tRetry = now + GRandInRange(g_lmGoalRetryDelay[0], g_lmGoalRetryDelay[1]);
            break;
        }
        case GOALCMDK_Flee: {
            GOALFLEE *flee = (GOALFLEE *)PushStepGoal(GOAL_GUARD(goal), GOALCID_Flee);
            flee->ptarget = (LO *)pcmd->args.arg;
            flee->field_0x40 = pcmd->args.argf;
            flee->Activate();
            break;
        }
        case GOALCMDK_SnapToPoint: {
            GOALSNAPTOPOINT *snap = (GOALSNAPTOPOINT *)PushStepGoal(GOAL_GUARD(goal), GOALCID_SnapToPoint);
            snap->target.pos = GOAL_GUARD(goal)->posCopy;
            snap->Activate();
            break;
        }
        }
        if (fReleaseAlert) SetGuardAlertObject(GOAL_GUARD(goal), 0);
    }
}
}
