// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "clock.h"
#include "goals.h"
#include "sly2.h"
#include "sw.h"
#include "po.h"
#include "jt.h"
#include "goalcmd.h"
#include "jtzappart.h"
struct HITFX;
extern "C" {
s32 FGoalAnimDone(struct GOALANIM *goal);
s32 FGoalNoticeDone(struct GOALNOTICE *goal);
s32 FGuardScriptDone(struct GUARDSCRIPTBEH *beh);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void GoalBrain_AbsorbDamage(GOAL *goal, int damage, sptr source);
void GoalBrain_ChooseNextCommand(GOALBRAIN *);
u64 GoalBrain_FGotoTargetInWorld(GOALBRAIN *pbrain);
void GoalBrain_SetCommand(GOALBRAIN *, GOALCMD *);
void HitFx_Remove(HITFX *);
HITFX *PhitfxChooseForGuard(STEPGUARD *, HITFX *);
struct LO;
s128 PosLoWorld(LO *plo);
void SetSearchGoal(GOALSEARCH *, GOAL *);
extern "C" struct HITFX *SpawnSwHitFx(SW *sw, int kind, QW pos, LO *arg);
s32 FGoalSearchDone(struct GOALSEARCH *goal);
void *PstepguardOwnerOfObject(LO *);
s32 GoalBrain_FHasRefLists(struct GOALBRAIN *goal);
s32 FGoalStunDone(struct GOALB0 *pgoal);
s32 FGoalFleeDone(struct GOALFLEE *pgoal);
int FGoalSnapToPointDone(GOALSNAPTOPOINT *pgoal);
s32 Goal_FHasActiveLinked(GOAL *goal);
int FIsGuardFleeClass(STEPGUARD *self, BASIC *pbasic);
float GRandGuardFleeDuration(void *pguard);
extern SW g_sw;

/* go for the target: flee it when FIsGuardFleeClass says so, else an animation goal aimed at it */
static inline void SetTargetCommand(GOALCMD *pcmd, GOALBRAIN *goal, LO *ptarget)
{
    if (FIsGuardFleeClass(GOAL_GUARD(goal), ptarget)) {
        pcmd->type = GOALCMDK_Flee;
        pcmd->args.arg = ptarget;
        pcmd->args.argf = GRandGuardFleeDuration(GOAL_GUARD(goal));
    } else {
        pcmd->args.arg = ptarget;
        pcmd->type = GOALCMDK_Anim;
    }
}

void GoalBrain_Update(GOALBRAIN *goal) {
    Goal_Update(goal);
    while (Goal_FHasActiveLinked(goal) == 0) {
        GOALCMD cmdOld(goal->cmd);
        switch (goal->cmd.type) {
        case GOALCMDK_Idle:
        case GOALCMDK_GotoTarget:
        case GOALCMDK_Anim9E:
        {
            NEWGOALCMD next;
            if (!GoalBrain_FHasRefLists(goal)) {
                STEPGUARD *pguard = GOAL_GUARD(goal);
                LO *ptarget = (LO *)pguard->Slot88();
                if (ptarget) {
                    SetTargetCommand(&next, goal, ptarget);
                } else {
                    HITFX *phitfx = PhitfxChooseForGuard(GOAL_GUARD(goal), 0);
                    if (phitfx) {
                        next.args.arg = phitfx;
                        next.type = GOALCMDK_Search;
                    } else {
                        u32 type = goal->cmd.type;
                        if (type == GOALCMDK_Anim9E && g_2dded0.t < goal->tRetry) {
                            next.type = type;
                        } else {
                            if (!GoalBrain_FGotoTargetInWorld(goal))
                                next.type = GOALCMDK_Idle;
                            else
                                next.type = GOALCMDK_GotoTarget;
                        }
                    }
                }
            } else {
                next.type = GOALCMDK_B2;
            }
            GoalBrain_SetCommand(goal, &next);
            break;
        }
        case GOALCMDK_Search:
        {
            if (GoalBrain_FHasRefLists(goal)) {
                NEWGOALCMD next;
                next.type = GOALCMDK_B2;
                GoalBrain_SetCommand(goal, &next);
            } else {
                STEPGUARD *pguard = GOAL_GUARD(goal);
                LO *ptarget = (LO *)pguard->Slot88();
                if (ptarget) {
                    NEWGOALCMD next;
                    SetTargetCommand(&next, goal, ptarget);
                    GoalBrain_SetCommand(goal, &next);
                } else {
                    GOALSEARCH *search = (GOALSEARCH *)goal->pgoalChild;
                    HITFX *current = (HITFX *)search->pgoalSearch;
                    HITFX *chosen = PhitfxChooseForGuard(GOAL_GUARD(goal), current);
                    if (chosen != current) {
                        SetSearchGoal(search, (GOAL *)chosen);
                    } else if (FGoalSearchDone(search)) {
                        NEWGOALCMD next;
                        next.type = GOALCMDK_Idle;
                        GoalBrain_SetCommand(goal, &next);
                    }
                }
            }
            break;
        }
        case GOALCMDK_Anim:
        {
            if (GoalBrain_FHasRefLists(goal)) {
                NEWGOALCMD next;
                next.type = GOALCMDK_B2;
                GoalBrain_SetCommand(goal, &next);
            } else if (FGoalAnimDone((GOALANIM *)goal->pgoalChild)) {
                NEWGOALCMD next;
                if (FIsBasicDerivedFrom(GOAL_GUARD(goal), 0x3B)) {
                    next.type = GOALCMDK_AnimB4;
                    next.args.arg = goal->cmd.args.arg;
                } else {
                    next.type = GOALCMDK_Notice;
                    next.args.arg = goal->cmd.args.arg;
                }
                GoalBrain_SetCommand(goal, &next);
            }
            break;
        }
        case GOALCMDK_Script:
            if (FGuardScriptDone((struct GUARDSCRIPTBEH *)goal->pgoalChild)) GoalBrain_ChooseNextCommand(goal);
            break;
        case GOALCMDK_Notice:
        {
            GOALNOTICE *notice = (GOALNOTICE *)goal->pgoalChild;
            if (GoalBrain_FHasRefLists(goal)) {
                NEWGOALCMD next;
                next.type = GOALCMDK_B2;
                GoalBrain_SetCommand(goal, &next);
            } else if (!FGoalNoticeDone(notice)) {
                STEPGUARD *pguard = GOAL_GUARD(goal);
                LO *ptarget = (LO *)pguard->Slot88();
                if (ptarget != GOAL_GUARD(goal)->pbasicAlert) {
                    NEWGOALCMD next;
                    if (ptarget) {
                        SetTargetCommand(&next, goal, ptarget);
                    } else {
                        next.type = GOALCMDK_Idle;
                        LO *pother = notice->ptarget;
                        if (pother) {
                            if (FIsBasicDerivedFrom(pother, CID_JT)) {
                                if (((PO *)pother)->NAlertLevel() == 2) {
                                    void *pvictim = PstepguardOwnerOfObject(((JTZAP *)((JT *)pother)->PvZap())->ptarget);
                                    if (pvictim) {
                                        if (pvictim != GOAL_GUARD(goal)) {
                                            next.args.arg = pvictim;
                                            next.type = GOALCMDK_Anim9E;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    GoalBrain_SetCommand(goal, &next);
                }
            } else {
                NEWGOALCMD next;
                next.type = GOALCMDK_Idle;
                GoalBrain_SetCommand(goal, &next);
            }
            break;
        }
        case GOALCMDK_Start:
        {
            NEWGOALCMD next;
            next.type = GOALCMDK_Idle;
            GoalBrain_SetCommand(goal, &next);
            break;
        }
        case GOALCMDK_B2:
        {
            if (!GoalBrain_FHasRefLists(goal)) {
                NEWGOALCMD next;
                next.type = GOALCMDK_Idle;
                GoalBrain_SetCommand(goal, &next);
            }
            break;
        }
        case GOALCMDK_Flinch:
        {
            if (FGoalAnimDone((GOALANIM *)goal->pgoalChild)) {
                HITFX *phitfx = SpawnSwHitFx(&g_sw, 0, PosLoWorld(goal->pstep), GOAL_GUARD(goal));
                NEWGOALCMD next;
                next.type = GOALCMDK_Search;
                next.args.arg = phitfx;
                GoalBrain_SetCommand(goal, &next);
                HitFx_Remove(phitfx);
            }
            break;
        }
        case GOALCMDK_Grab:
        {
            GOALGRAB *pgrab = (GOALGRAB *)goal->pgoalChild;
            if (FGoalAnimDone(pgrab)) {
                int phase = pgrab->phase;
                if (phase != -1) {
                    if (phase == 3) GoalBrain_ChooseNextCommand(goal);
                } else {
                    GoalBrain_AbsorbDamage(goal, -50, (sptr)pgrab->psoHeld);
                    if (goal->cmd.type == GOALCMDK_Grab) GoalBrain_ChooseNextCommand(goal);
                }
            }
            break;
        }
        case GOALCMDK_B0:
            if (FGoalStunDone((struct GOALB0 *)goal->pgoalChild)) GoalBrain_ChooseNextCommand(goal);
            break;
        case GOALCMDK_HitA1:
            if (FGoalAnimDone((GOALANIM *)goal->pgoalChild)) GoalBrain_ChooseNextCommand(goal);
            break;
        case GOALCMDK_HitA2:
            if (FGoalAnimDone((GOALANIM *)goal->pgoalChild)) GoalBrain_ChooseNextCommand(goal);
            break;
        case GOALCMDK_SnapToPoint:
            if (FGoalSnapToPointDone((GOALSNAPTOPOINT *)goal->pgoalChild)) GoalBrain_ChooseNextCommand(goal);
            break;
        case GOALCMDK_Flee:
            if (FGoalFleeDone((struct GOALFLEE *)goal->pgoalChild)) GoalBrain_ChooseNextCommand(goal);
            break;
        default:
            break;
        }
        if (GoalBrain_FCmdEqual(&goal->cmd, &cmdOld)) break;
    }
}
}
