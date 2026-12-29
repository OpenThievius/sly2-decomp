// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorquad.h"
#include "wkr.h"
#include "stepguard.h"
#include "goals.h"
#include "bentley.h"
#include "sw.h"
#include "clock.h"
#include "jt.h"
#include "murray.h"
#include "so_api.h"

/* a GOALCMD whose arguments are a hit */
struct HITCMD { int type; char pad4[0xC]; WKR hit; };
/* the guard's vtable, as far as the entry where STEPGUARD overrides STEP::FLethalHit with a check that takes the hit */
struct LETHALVTABLE { char pad[0x2B0]; short delta; short index; int (*FIsGuardWkrLethal)(void *, void *); };
struct LETHALGUARDVIEW { char pad[0xC]; LETHALVTABLE *pvtable; };
extern "C" {
int Goal_FHandleMessage(void *, int, void *);
void PlayMurrayEffectB(MURRAY *pmurray, QW pos);
void PlayMurrayEffectA(MURRAY *pmurray, QW pos);
struct HITFX;
struct HITFXDEF;
struct LO;
HITFX *PhitfxSpawn(HITFXDEF *pdef, QW pos, LO *ploTarget);
void SetGuardMode(STEPGUARD *pguard, int mode);
void GoalBrain_SetCommand(GOALBRAIN *goal, GOALCMD *pcmd);
struct SO;
int GrficFromAlo(SO *palo, int grftak);
struct ALERT;
void SetAlertState(ALERT *palert, int nState);
void GoalFlinch_SetState(GOALFLINCH *pgoal, int state);
struct ASEG;
struct ALO;
struct ASEGA;
void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
u64 GrfsgsFromSgs(int);
struct STEPGUARDVIEW;
s32 func_0020A378(struct STEPGUARDVIEW *pguard, struct LO *plo, u64 grfsgs);
int func_0020A298(STEPGUARD *pguard, LO *plo, u64 grfsgs);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int ItakFromGrftak(unsigned mask);
struct GUARDANIM;
GUARDANIM *PguardanimBestMatch(STEPGUARD *pguard, u64 grf);
QW bevy_camera_follow_track_heading_weight(LO *from, LO *to, QW vector);
s128 PosLoWorld(LO *plo);
MATRIX4 *PmatLoWorld(LO *plo);
}
extern void *g_2f7900;
#ifdef __mips__
extern void *B_003E14BC;
extern void *g_sw_phitfxdef;
#else
/* the world's fields, by name where the host layout differs */
#define B_003E14BC (*(void **)&g_sw.field_0x402C)
#define g_sw_phitfxdef (*(void **)&g_sw.phitfxdef)
#endif
extern SW g_sw;
extern float D_002BE620;
/* the exported symbol takes the goal as a char pointer */
extern "C" int GoalBrain_FHandleMessage(char *pgoal, int nMsg, WKR *phit)
{
    GOALBRAIN *goal = (GOALBRAIN *)pgoal;
    HITCMD cmd;
    if (nMsg == 0xC) {
        WKR *phitWork = phit;
        LETHALGUARDVIEW *pview = (LETHALGUARDVIEW *)goal->pstep;
        if (pview->pvtable->FIsGuardWkrLethal((char *)pview + pview->pvtable->delta, phit)) {
            if (g_2f7900 && phit->psoSource == (SO *)g_2f7900 && phit->grftak == 0x40000 && *(int *)((sptr)phit->psoSource + 0x143C))
                PlayMurrayEffectB((MURRAY *)g_2f7900, PosLoWorld(goal->pstep));
            if (phit->grftak == 0x40000) {
                void *fx = B_003E14BC;
                PhitfxSpawn((HITFXDEF *)fx, PosLoWorld(goal->pstep), goal->pstep);
            }
            memset(&cmd, 0, sizeof(cmd));
            cmd.type = GOALCMDK_HitA3;
            cmd.hit = *phit;
            cmd.hit.flags = 0x40;
            GoalBrain_SetCommand(goal, (GOALCMD *)&cmd);
            return 1;
        }
        STEPGUARD *pguard = GOAL_GUARD(goal);
        int mode = pguard->mode;
        switch (mode) {
        case 0xE:
            SetGuardMode(pguard, -1);
            break;
        case 0xD:
        case 8:
            phit->damage <<= 2;
            break;
        }
        if (GOAL_GUARD(goal)->fNoDamage)
            phit->damage = 0;
        GOALCMDK kindNow = (GOALCMDK)goal->cmd.type;
        if (GOAL_GUARD(goal)->field_0x4A4 && kindNow != GOALCMDK_HitA3 && kindNow != GOALCMDK_Script && (phit->grftak == 0x4000 || phit->grftak == 0x2000)) {
            SetSoImpactKind((SO *)goal->pstep, 0);
            memset(&cmd, 0, sizeof(cmd));
            cmd.type = GOALCMDK_SnapToPoint;
            GoalBrain_SetCommand(goal, (GOALCMD *)&cmd);
            return 1;
        }
        switch (kindNow) {
        case GOALCMDK_HitA1:
            if (!(GrficFromAlo(goal->pstep, phit->grftak) & 0x40)) {
                int grftak = GOAL_GUARD(goal)->grftakCommand9;
                if (!(phit->grftak & grftak) || (((GOALHIT *)goal->pgoalChild)->args.grfHit & grftak))
                    return 1;
            }
            break;
        case GOALCMDK_HitA2:
            if (!(phit->grftak & GOAL_GUARD(goal)->grftakCommandA))
                return 1;
            break;
        case GOALCMDK_HitA3: {
            int grftak = GOAL_GUARD(goal)->grftakCommandB;
            if (!(phit->grftak & grftak))
                return 1;
            if (!(((GOALHIT *)goal->pgoalChild)->args.grfHit & grftak))
                break;
            return 1;
        }
        }
        pguard = GOAL_GUARD(goal);
        if (pguard->pbasicAlert == (BASIC *)phit->psoSource)
            SetAlertState(pguard->palert, 5);
        if (phit->grftak == 0x80000 && (phit->flags & 8)) {
            if (goal->cmd.type == GOALCMDK_Flinch) {
                GOALFLINCH *flinch = (GOALFLINCH *)goal->pgoalChild;
                GoalFlinch_SetState(flinch, 0);
                float tMin = g_2dded0.t + D_002BE620;
                float tNext = flinch->tNext;
                flinch->tNext = tMin < tNext ? tNext : tMin;
            } else {
                GOAL_GUARD(goal)->field_0xE88 += phit->damage;
                if (GOAL_GUARD(goal)->field_0xE88 <= 0) {
                    GOAL_GUARD(goal)->field_0xE88 = GOAL_GUARD(goal)->field_0xE84;
                    memset(&cmd, 0, sizeof(cmd));
                    cmd.type = GOALCMDK_Flinch;
                    GoalBrain_SetCommand(goal, (GOALCMD *)&cmd);
                } else {
                    ApplyAsegToHandle(GOAL_GUARD(goal)->pasegB, (ALO *)goal->pstep, 0.0f, 1.0f, 1, &GOAL_GUARD(goal)->pasegaB);
                }
            }
        } else {
            if (phit->grftak == 0x200000 && (phit->flags & 8) && func_0020A378((struct STEPGUARDVIEW *)goal->pstep, (struct LO *)phit->psoSource, GrfsgsFromSgs(6))) {
                STEPGUARD *pguardHit = GOAL_GUARD(goal);
                int health = pguardHit->field_0x33C + phit->damage;
                pguardHit->field_0x33C = health > 4 ? health : 5;
                PhitfxSpawn((HITFXDEF *)g_sw.field_0x4028, PosLoWorld(goal->pstep), goal->pstep);
                memset(&cmd, 0, sizeof(cmd));
                cmd.type = GOALCMDK_Grab;
                cmd.hit.psoSource = phit->psoSource;
                GoalBrain_SetCommand(goal, (GOALCMD *)&cmd);
            } else if (phit->grftak == 0x1000000 && (phit->flags & 8)) {
                memset(&cmd, 0, sizeof(cmd));
                if (func_0020A298((STEPGUARD *)goal->pstep, (LO *)phit->psoSource, GrfsgsFromSgs(0x17)))
                    cmd.type = GOALCMDK_HitA2;
                else
                    cmd.type = GOALCMDK_HitA1;
                cmd.hit = *phit;
                goal->cmd.type = GOALCMDK_Nil;
                GoalBrain_SetCommand(goal, (GOALCMD *)&cmd);
                SetGuardMode((STEPGUARD *)goal->pstep, 8);
            } else if (phit->grftak == 0x2000000 && (phit->flags & 8)) {
                memset(&cmd, 0, sizeof(cmd));
                if (func_0020A298((STEPGUARD *)goal->pstep, (LO *)phit->psoSource, GrfsgsFromSgs(0x17)))
                    cmd.type = GOALCMDK_HitA2;
                else
                    cmd.type = GOALCMDK_HitA1;
                cmd.hit = *phit;
                goal->cmd.type = GOALCMDK_Nil;
                GoalBrain_SetCommand(goal, (GOALCMD *)&cmd);
                SetGuardMode((STEPGUARD *)goal->pstep, 0x22);
            } else if (phit->flags & 0xF0) {
                int flags = phit->flags;
                memset(&cmd, 0, sizeof(cmd));
                void *phitfxdef;
                if (phit->grftak == 0x40000)
                    phitfxdef = B_003E14BC;
                else
                    phitfxdef = g_sw_phitfxdef;
                PhitfxSpawn((HITFXDEF *)phitfxdef, PosLoWorld(goal->pstep), goal->pstep);
                int kindRunning = goal->cmd.type;
                if (kindRunning < GOALCMDK_HitA3) {
                    if (kindRunning >= GOALCMDK_Flinch) {
                        if (FIsBasicDerivedFrom((BASIC *)phit->psoSource, 0x65) && (flags & 0xB0))
                            flags |= 0x40;
                    }
                }
                if (func_0020A298((STEPGUARD *)goal->pstep, (LO *)phit->psoSource, GrfsgsFromSgs(0x17)))
                    flags |= 0x80;
                if (flags & 0x40)
                    flags &= ~0xB0;
                if (flags & 0xA0)
                    flags &= ~0x10;
                if (flags & 0x80) {
                    flags &= ~0x20;
                    int kindA = GOAL_GUARD(goal)->aarefA[ItakFromGrftak(phit->grftak)].kind;
                    if (kindA == -1) {
                        if (GOAL_GUARD(goal)->aarefB[ItakFromGrftak(phit->grftak)].kind != kindA) {
                            flags &= ~0x80;
                            flags |= 0x20;
                        }
                    }
                    if (GOAL_GUARD(goal)->aarefA[ItakFromGrftak(phit->grftak)].kind == -1) {
                        if (!PguardanimBestMatch((STEPGUARD *)goal->pstep, GrfsgsFromSgs(6))) {
                            flags &= ~0x80;
                            flags |= 0x20;
                        }
                    }
                }
                if (flags & 0x10) {
                    STEPGUARD *pguardArmor = GOAL_GUARD(goal);
                    if (pguardArmor->field_0x340 < 1) {
                        flags |= 0x20;
                    } else {
                        pguardArmor->field_0x344 += phit->damage;
                        STEPGUARD *pguardNow = GOAL_GUARD(goal);
                        if (pguardNow->field_0x344 > 0) {
                            ApplyAsegToHandle(pguardNow->paseg, (ALO *)pguardNow, 0.0f, 1.0f, 1, &pguardNow->pasega);
                            GOAL_GUARD(goal)->field_0x360 = g_2dded0.t;
                        } else {
                            flags |= 0x20;
                        }
                    }
                }
                if (flags & 0xA0) {
                    GOAL_GUARD(goal)->field_0x344 = GOAL_GUARD(goal)->field_0x340;
                    STEPGUARD *pguardLoss = GOAL_GUARD(goal);
                    int armor = pguardLoss->field_0x340;
                    int loss;
                    if (armor > 0)
                        loss = -armor;
                    else
                        loss = phit->damage;
                    int health = pguardLoss->field_0x33C + loss;
                    if (health < 0)
                        health = 0;
                    pguardLoss->field_0x33C = health;
                    if (GOAL_GUARD(goal)->field_0x33C > 0) {
                        cmd.type = (flags & 0x80) ? GOALCMDK_HitA2 : GOALCMDK_HitA1;
                        cmd.hit = *phit;
                        phitWork = &cmd.hit;
                    } else {
                        flags |= 0x40;
                    }
                }
                if (flags & 0x40) {
                    cmd.type = GOALCMDK_HitA3;
                    cmd.hit = *phitWork;
                    phitWork = &cmd.hit;
                }
                if (flags & 0xE0) {
                    if (FIsBasicDerivedFrom((BASIC *)phitWork->psoSource, CID_JT)) {
                        QW posGuard = PosLoWorld(goal->pstep);
                        QW posSource = PosLoWorld((LO *)((sptr)phitWork->psoSource));
                        QW offset = VectorHolderMoveFloat(-150.0f).m_q;
                        MATRIX4 *pmat = PmatLoWorld((LO *)phitWork->psoSource);
                        QW away = VectorSub(posGuard, ScaleAddX(posSource, pmat->row[0], offset));
                        if (FIsBasicDerivedFrom((BASIC *)phitWork->psoSource, CID_MURRAY)) {
                            BENTLEY *pbentley = (BENTLEY *)phitWork->psoSource;
                            if (pbentley->state == 0xC) {
                                VECTORQUAD heading;
                                heading.q = bevy_camera_follow_track_heading_weight(0, pbentley, away);
                                heading.v.x *= 0.25f;
                                away = bevy_camera_follow_track_heading_weight((LO *)pbentley, 0, heading.q);
                            }
                        }
                        QW unit = ScaleByReciprocalX(away, SqrtX(SquaredLength(away)));
                        phitWork->vel = VectorScaleX(unit, VectorHolderFromFloat(500.0f).m_q);
                    } else if (GOAL_GUARD(goal)->mode == -1 && FIsBasicDerivedFrom((BASIC *)phitWork->psoSource, CID_STEPGUARD)
                               && ((STEPGUARD *)phitWork->psoSource)->mode == 0x22) {
                        SetGuardMode((STEPGUARD *)goal->pstep, 0x22);
                    }
                    goal->cmd.type = GOALCMDK_Nil;
                    GoalBrain_SetCommand(goal, (GOALCMD *)&cmd);
                }
            }
        }
        if (g_2f7900 && phitWork->grftak == 0x20000)
            PlayMurrayEffectA((MURRAY *)g_2f7900, PosLoWorld(goal->pstep));
        return 1;
    }
    return Goal_FHandleMessage(goal, nMsg, phit);
}
