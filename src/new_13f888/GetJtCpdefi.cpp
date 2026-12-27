// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "jt.h"
#include "clock.h"
#include "cm.h"
#include "clq.h"

extern "C" {
void GetSoCpdefi__FP2SOfP6CPDEFI(JT *, CPDEFI *);
struct LO;
s128 PosLoWorld(LO *plo);
struct SMP;
float GSmooth__FfffP3SMPPf(float value, float target, float dt, SMP *smooth, float *newVelocity);
QW ApproachPointWithRamp(float dt, QW current, QW goal, SMP *smoothing, QW *velocityOut);
struct ATTACH;
void GetAttachCpdefi(ATTACH *pattach, CPDEFI *pcpdefi);
void func_0019C8B0(void *, CPDEFI *);
struct JTZAP;
struct ZAPXP;
void bevy_player_p7_damage_1a2160(JTZAP *pzap, ZAPXP *pxp);
extern char D_002BCCB8[];
extern char D_002BCCC8[];
extern SMP D_002BCCD8;
extern float RO_002BCC98;
extern float RO_002BCC9C;
extern float RO_002BCCA0;
extern float RO_002BCCA4;
extern float RO_002BCCA8;
extern float RO_002BCCAC;
extern float RO_002BCCB0;
extern float RO_002BCCB4;
extern CLQ D_002BCCF0;
extern QW g_2a2dd0;
extern LM g_2bbb60;
static inline float GClamp(float g, float lo, float hi)
{
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}
void GetJtCpdefi(JT *pjt, CPDEFI *pcpdefi) {
    float posFollow[4];
    GetSoCpdefi__FP2SOfP6CPDEFI(pjt, pcpdefi);
    if (pjt->fLook != 0) {
        pcpdefi->pos = pjt->look;
        pjt->zCpdefiGoal = ((float *)&pjt->look)[2];
    } else {
        QW pos = PosLoWorld(pjt);
        float z = LaneZInGeneralRegister(pos);
        pjt->Slot97(posFollow);
        float dzMin, dzMax;
        if (pjt->field_0x434 != 0) {
            dzMin = RO_002BCCA0;
            dzMax = RO_002BCCA4;
        } else if (pjt->jmpState == 0x16) {
            dzMin = RO_002BCCB0;
            dzMax = RO_002BCCB4;
        } else {
            dzMin = RO_002BCCA8;
            dzMax = RO_002BCCAC;
        }
        float zGoal = GClamp(posFollow[2], z + dzMin, z + dzMax);
        pjt->zCpdefiGoal = zGoal;
        if (B_002DDF40.fCut != 0 || B_002DDF40.psoCpdefi != pjt) {
            ((f32 *)&pcpdefi->pos)[2] = zGoal;
        } else {
            void *table = pjt->field_0x434 != 0 ? &D_002BCCC8 : &D_002BCCB8;
            float smoothed = GSmooth__FfffP3SMPPf(pjt->zCpdefi, pjt->zCpdefiGoal, g_2dded0.dt, (SMP *)table, 0);
            float zMin = z + RO_002BCC98;
            float zMax = z + RO_002BCC9C;
            ((f32 *)&pcpdefi->pos)[2] = smoothed;
            float clamped;
            if (smoothed < zMin) {
                clamped = zMin;
            } else {
                if (zMax < smoothed)
                    clamped = zMax;
                else
                    clamped = smoothed;
            }
            ((f32 *)&pcpdefi->pos)[2] = clamped;
        }
        ((f32 *)&pcpdefi->pos)[0] = posFollow[0];
        ((f32 *)&pcpdefi->pos)[1] = posFollow[1];
    }
    {
        QW smoothed = ApproachPointWithRamp(g_2dded0.dt, pjt->dir, g_2a2dd0, &D_002BCCD8, 0);
        pjt->dir = smoothed;
        QW sum = VectorAdd(pcpdefi->pos, smoothed);
        pcpdefi->pos = sum;
        pjt->look = sum;
    }
    pjt->zCpdefi = ((f32 *)&pcpdefi->pos)[2];
    if (pjt->jmpState != -1) func_0019C8B0(pjt->PvJmp(), pcpdefi);
    if (pjt->field_0x4CC != -1) GetAttachCpdefi((ATTACH *)pjt->PvAttach(), pcpdefi);
    if (pjt->zapState != -1) bevy_player_p7_damage_1a2160((JTZAP *)pjt->PvZap(), (ZAPXP *)pcpdefi);
    {
        QW omega = pjt->Slot34();
        float speedTurn = LaneX(SqrtX(SquaredLength(omega)));
        float uAdjust = D_002BCCF0.g0 + speedTurn * (D_002BCCF0.g1 + speedTurn * D_002BCCF0.g2);
        float uMin = g_2bbb60.gMin;
        float uMax = g_2bbb60.gMax;
        if (uAdjust < uMin) {
            uAdjust = uMin;
        } else if (uMax < uAdjust) {
            uAdjust = uMax;
        }
        pcpdefi->sAdjust *= uAdjust;
    }
}
}
