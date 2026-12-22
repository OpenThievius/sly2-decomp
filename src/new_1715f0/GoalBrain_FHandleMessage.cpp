// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct HIT {
    int ploSource;        // 0x00
    int a4, a8;
    int grftak;           // 0x0C
    int cDamage;          // 0x10
    char pad14[0x1C];
    QW vecImpulse;        // 0x30
    int a40;
    unsigned grfhit;      // 0x44
    char pad48[0x18];
};
enum CMDK { CMDK_Nil = -1 };
struct CMD { int kind; char pad4[0xC]; HIT hit; };
struct VT { char pad[0x2B0]; short delta; short idx; int (*fn)(void *, void *); };
struct OBJ { char pad[0xC]; VT *vt; };
extern "C" {
int Goal_FHandleMessage(void *, int, void *);
void func_001B9DB8(void *, QW);
void func_001B9D28(void *, QW);
s32 PhitfxSpawn(void *, QW, void *);
void SetGuardMode(void *, int);
void GoalBrain_SetCommand(void *, void *);
void func_001F7A68(void *, int);
int GrficFromAlo(void *, int);
void SetAlertState(void *, int);
void GoalFlinch_SetState(void *, int);
void ApplyAsegToHandle(void *, void *, float, float, int, void *);
u64 GrfsgsFromSgs(int);
int func_0020A378(void *, int, u64);
int func_0020A298(void *, int, u64);
int FIsBasicDerivedFrom(int, int);
int func_001F78A0(int);
void *PguardanimBestMatch(void *, u64);
QW bevy_camera_follow_track_heading_weight(int, void *, QW);
QW PosLoWorld(void *);
QW *PmatLoWorld(int);

}
extern void *g_2f7900;
#ifdef __mips__
extern void *B_003E14BC;
extern void *B_003E14B0;
#else
/* the world's fields, by name where the host layout differs */
#include "sw.h"
#define B_003E14BC (*(void **)&((SW *)B_003DD490)->field_0x402C)
#define B_003E14B0 (*(void **)&((SW *)B_003DD490)->phitfxdef)
#endif
extern char B_003DD490[];
extern float g_2dded0;
extern float D_002BE620;
union VU_SCALE { QW q; VECTOR v; };
int GoalBrain_FHandleMessage(char *pgoal, int nMsg, HIT *phit)
{
    CMD cmd;
    if (nMsg == 0xC) {
    HIT *phitWork = phit;
    OBJ *pguardObj = *(OBJ **)(pgoal + 0x10);
    if (pguardObj->vt->fn((char *)pguardObj + pguardObj->vt->delta, phit)) {
        if (g_2f7900) {
            if (phit->ploSource == (int)g_2f7900) {
                if (phit->grftak == 0x40000) {
                    if (*(int *)(phit->ploSource + 0x143C)) {
                        func_001B9DB8(g_2f7900, PosLoWorld(*(void **)(pgoal + 0x10)));
                    }
                }
            }
        }
        if (phit->grftak == 0x40000) {
            void *fx = B_003E14BC;
            PhitfxSpawn(fx, PosLoWorld(*(void **)(pgoal + 0x10)), *(void **)(pgoal + 0x10));
        }
        memset(&cmd, 0, 0x70);
        cmd.kind = 0xB;
        cmd.hit = *phit;
        cmd.hit.grfhit = 0x40;
        GoalBrain_SetCommand(pgoal, &cmd);
        return 1;
    }
    char *pguard = *(char **)(pgoal + 0x10);
    int mode = *(int *)(pguard + 0xFBC);
    switch (mode) {
    case 0xE:
        SetGuardMode(pguard, -1);
        break;
    case 0xD:
    case 8:
        phit->cDamage = phit->cDamage << 2;
        break;
    }
    if (*(int *)(*(char **)(pgoal + 0x10) + 0x29C))
        phit->cDamage = 0;
    CMDK kindNow = *(CMDK *)(pgoal + 0x30);
    if (*(int *)((*(char **)(pgoal + 0x10)) + 0x4A4) && kindNow != 0xB && kindNow != 5 && (phit->grftak == 0x4000 || phit->grftak == 0x2000)) {
        func_001F7A68((*(char **)(pgoal + 0x10)), 0);
        memset(&cmd, 0, 0x70);
        cmd.kind = 0x13;
        GoalBrain_SetCommand(pgoal, &cmd);
        return 1;
    }
    switch (kindNow) {
    case 9:
        if (!(GrficFromAlo((*(char **)(pgoal + 0x10)), phit->grftak) & 0x40)) {
            int hitA = *(int *)(*(char **)(pgoal + 0x10) + 0x350);
            if (!(phit->grftak & hitA) || (*(int *)(*(char **)(pgoal + 0x18) + 0x5C) & hitA))
                return 1;
        }
        break;
    case 0xA:
        if (!(phit->grftak & *(int *)((*(char **)(pgoal + 0x10)) + 0x354)))
            return 1;
        break;
    case 0xB: {
        int knock = *(int *)((*(char **)(pgoal + 0x10)) + 0x358);
        if (!(phit->grftak & knock))
            return 1;
        if (!(*(int *)(*(char **)(pgoal + 0x18) + 0x5C) & knock))
            break;
        return 1;
    }
    }
    pguard = *(char **)(pgoal + 0x10);
    if (*(int *)(pguard + 0x38C) == phit->ploSource)
        SetAlertState(*(void **)(pguard + 0x3CC), 5);
    if (phit->grftak == 0x80000 && (phit->grfhit & 8)) {
        if (*(int *)(pgoal + 0x30) == 8) {
            char *child = *(char **)(pgoal + 0x18);
            GoalFlinch_SetState(child, 0);
            float tMin = g_2dded0 + D_002BE620;
            float tEnd = *(float *)(child + 0x58);
            *(float *)(child + 0x58) = tMin < tEnd ? tEnd : tMin;
        } else {
            *(int *)(*(char **)(pgoal + 0x10) + 0xE88) += phit->cDamage;
            if (*(int *)(*(char **)(pgoal + 0x10) + 0xE88) <= 0) {
                *(int *)(*(char **)(pgoal + 0x10) + 0xE88) = *(int *)(*(char **)(pgoal + 0x10) + 0xE84);
                memset(&cmd, 0, 0x70);
                cmd.kind = 8;
                GoalBrain_SetCommand(pgoal, &cmd);
            } else {
                ApplyAsegToHandle(*(void **)(*(char **)(pgoal + 0x10) + 0xE8C), *(char **)(pgoal + 0x10), 0.0f, 1.0f, 1, *(char **)(pgoal + 0x10) + 0xE90);
            }
        }
    } else {
        if (phit->grftak == 0x200000 && (phit->grfhit & 8) && func_0020A378(*(void **)(pgoal + 0x10), phit->ploSource, GrfsgsFromSgs(6))) {
            char *g = *(char **)(pgoal + 0x10);
            int health = *(int *)(g + 0x33C) + phit->cDamage;
            *(int *)(g + 0x33C) = health > 4 ? health : 5;
            char *sw = B_003DD490;
            PhitfxSpawn(*(void **)(sw + 0x4028), PosLoWorld(*(void **)(pgoal + 0x10)), *(void **)(pgoal + 0x10));
            memset(&cmd, 0, 0x70);
            cmd.kind = 7;
            cmd.hit.ploSource = phit->ploSource;
            GoalBrain_SetCommand(pgoal, &cmd);
        } else if (phit->grftak == 0x1000000 && (phit->grfhit & 8)) {
            memset(&cmd, 0, 0x70);
            if (func_0020A298(*(void **)(pgoal + 0x10), phit->ploSource, GrfsgsFromSgs(0x17)))
                cmd.kind = 0xA;
            else
                cmd.kind = 9;
            cmd.hit = *phit;
            *(int *)(pgoal + 0x30) = -1;
            GoalBrain_SetCommand(pgoal, &cmd);
            SetGuardMode(*(void **)(pgoal + 0x10), 8);
        } else if (phit->grftak == 0x2000000 && (phit->grfhit & 8)) {
            memset(&cmd, 0, 0x70);
            if (func_0020A298(*(void **)(pgoal + 0x10), phit->ploSource, GrfsgsFromSgs(0x17)))
                cmd.kind = 0xA;
            else
                cmd.kind = 9;
            cmd.hit = *phit;
            *(int *)(pgoal + 0x30) = -1;
            GoalBrain_SetCommand(pgoal, &cmd);
            SetGuardMode(*(void **)(pgoal + 0x10), 0x22);
        } else if (phit->grfhit & 0xF0) {
            int flags = phit->grfhit;
            memset(&cmd, 0, 0x70);
            void *fx;
            if (phit->grftak == 0x40000)
                fx = B_003E14BC;
            else
                fx = B_003E14B0;
            PhitfxSpawn(fx, PosLoWorld(*(void **)(pgoal + 0x10)), *(void **)(pgoal + 0x10));
            int kindRunning = *(int *)(pgoal + 0x30);
            if (kindRunning < 0xB) {
                if (kindRunning >= 8) {
                    if (FIsBasicDerivedFrom(phit->ploSource, 0x65) && (flags & 0xB0))
                        flags |= 0x40;
                }
            }
            if (func_0020A298(*(void **)(pgoal + 0x10), phit->ploSource, GrfsgsFromSgs(0x17)))
                flags |= 0x80;
            if (flags & 0x40)
                flags &= ~0xB0;
            if (flags & 0xA0)
                flags &= ~0x10;
            if (flags & 0x80) {
                flags &= ~0x20;
                char *pguardHit = *(char **)(pgoal + 0x10);
                pguardHit += func_001F78A0(phit->grftak) * 16;
                int animA = *(int *)(pguardHit + 0x8D0);
                if (animA == -1) {
                    char *pguardAlt = *(char **)(pgoal + 0x10);
                    pguardAlt += func_001F78A0(phit->grftak) * 16;
                    if (*(int *)(pguardAlt + 0xA70) != animA) {
                        flags &= ~0x80;
                        flags |= 0x20;
                    }
                }
                char *pguardCheck = *(char **)(pgoal + 0x10);
                pguardCheck += func_001F78A0(phit->grftak) * 16;
                if (*(int *)(pguardCheck + 0x8D0) == -1) {
                    if (!PguardanimBestMatch(*(void **)(pgoal + 0x10), GrfsgsFromSgs(6))) {
                        flags &= ~0x80;
                        flags |= 0x20;
                    }
                }
            }
            if (flags & 0x10) {
                char *g = *(char **)(pgoal + 0x10);
                if (*(int *)(g + 0x340) < 1) {
                    flags |= 0x20;
                } else {
                    *(int *)(g + 0x344) += phit->cDamage;
                    char *gNow = *(char **)(pgoal + 0x10);
                    if (*(int *)(gNow + 0x344) > 0) {
                        ApplyAsegToHandle(*(void **)(gNow + 0x348), gNow, 0.0f, 1.0f, 1, gNow + 0x34C);
                        *(float *)(*(char **)(pgoal + 0x10) + 0x360) = g_2dded0;
                    } else {
                        flags |= 0x20;
                    }
                }
            }
            if (flags & 0xA0) {
                *(int *)(*(char **)(pgoal + 0x10) + 0x344) = *(int *)(*(char **)(pgoal + 0x10) + 0x340);
                char *g = *(char **)(pgoal + 0x10);
                int armor = *(int *)(g + 0x340);
                int loss;
                if (armor > 0)
                    loss = -armor;
                else
                    loss = phit->cDamage;
                int health = *(int *)(g + 0x33C) + loss;
                if (health < 0)
                    health = 0;
                *(int *)(g + 0x33C) = health;
                if (*(int *)(*(char **)(pgoal + 0x10) + 0x33C) > 0) {
                    cmd.kind = (flags & 0x80) ? 0xA : 9;
                    cmd.hit = *phit;
                    phitWork = &cmd.hit;
                } else {
                    flags |= 0x40;
                }
            }
            if (flags & 0x40) {
                cmd.kind = 0xB;
                cmd.hit = *phitWork;
                phitWork = &cmd.hit;
            }
            if (flags & 0xE0) {
                if (FIsBasicDerivedFrom(phitWork->ploSource, 0x34)) {
                    QW posGuard = PosLoWorld(*(void **)(pgoal + 0x10));
                    QW posSource = PosLoWorld((void *)phitWork->ploSource);
                    QW offset = VectorHolderMoveFloat(-150.0f).m_q;
                    QW *pmat = PmatLoWorld(phitWork->ploSource);
                    QW away = VectorSub(posGuard, ScaleAddX(posSource, pmat[0], offset));
                    if (FIsBasicDerivedFrom(phitWork->ploSource, 0x36)) {
                        int hitter = phitWork->ploSource;
                        if (*(int *)(hitter + 0x13D0) == 0xC) {
                            VU_SCALE heading;
                            heading.q = bevy_camera_follow_track_heading_weight(0, (void *)hitter, away);
                            heading.v.x *= 0.25f;
                            away = bevy_camera_follow_track_heading_weight(hitter, 0, heading.q);
                        }
                    }
                    QW unit = ScaleByReciprocalX(away, SqrtX(SquaredLength(away)));
                    phitWork->vecImpulse = VectorScaleX(unit, VectorHolderFromFloat(500.0f).m_q);
                } else {
                    if (*(int *)(*(char **)(pgoal + 0x10) + 0xFBC) == -1) {
                        if (FIsBasicDerivedFrom(phitWork->ploSource, 0x38)) {
                            if (*(int *)(phitWork->ploSource + 0xFBC) == 0x22)
                                SetGuardMode(*(void **)(pgoal + 0x10), 0x22);
                        }
                    }
                }
                *(int *)(pgoal + 0x30) = -1;
                GoalBrain_SetCommand(pgoal, &cmd);
            }
        }
    }
    if (g_2f7900) {
        if (phitWork->grftak == 0x20000)
            func_001B9D28(g_2f7900, PosLoWorld(*(void **)(pgoal + 0x10)));
    }
    return 1;
    }
    return Goal_FHandleMessage(pgoal, nMsg, phit);
}
