// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sly.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "asega.h"
#include "vectorquad.h"
#include "joy.h"
struct JTZAP;
struct RUNBL;
struct BLENDENTRY;
struct ATTACH;
struct JMPSTEER;

extern "C" {
extern char D_3DD490[];
extern QW g_2a2dd0;
extern float D_002BF35C;
extern float D_002BF3C0;
extern float D_002BF3C4;
extern float D_FLT_002BF3C8;
extern float D_002BF3CC;
float RadYawSo(SLY *pso);
struct JT;
void BuildJtTargetList(void *pv, JT *pjt, int grf);
void UpdateJtBinocInput(SLY *);
void UpdateJtStateTransitions(SLY *);
void UpdateJtCaneInput(SLY *);
void UpdateJtActiveHang__FP2JTP3JOY(SLY *psly);
void bevy_player_p18_gadget_glide_steer(JMPSTEER *pjmp);
void UpdateAttachMotion(ATTACH *pattach);
void bevy_player_p25_137218(struct JTHOLDER *pholder);
void SetJtGoalVelocityFromStick(SLY *psly, BLENDENTRY *aent, void *pactive, float radStick, float uStick);
void UpdateJtFocusLook(SLY *);
void SetRunBlendU(RUNBL *prunbl, float u);
struct STEP;
void SetStepRadTarget(STEP *pstep, float rad);
void TurnStepToLo(void *pstep, void *plo);
QW ComputePolarOffset(float, float, float);
struct LO;
QW bevy_camera_follow_track_heading_weight(LO *from, LO *to, QW vector);
int FGadgetAcquired(int);
struct JT;
void func_0018E1E0(JT *jt);
ASEGCHN *PchnFindAseg(ASEG *paseg, SO *pso, int dof, int fStripOnly);
QW VelLoFromAsega(float t, void *plo, ASEGA *asega);
void SetAsegaSpeed(ASEGA *, float);
struct JT;
void DrainJtPower(JT *pjt, f32 amount);
void SetJtState(SLY *, int, int);
void ReblendAsegbl(ASEGBL *pasegbl);
void UpdateZapPost(JTZAP *pzap);
void UpdateJtSafePoints(SLY *);
s32 FAsegaGone(ASEGA *asega);
void ReleaseAsegaHandle(ASEGA **ppasega);
}
float RadNormalize(float);
// steer-ok: GMax keeps the constant as the first operand of the max, so its result shares the constant's register (matching.md "Register allocation"); same form as HitFx_GIntensity's GMin
#ifdef __mips__
static inline float GMax(float a, float b) { return a >? b; }
#else
static inline float GMax(float a, float b) { return a > b ? a : b; } /* host: GCC 2.95 has no >? on clang */
#endif
float GLimitAbs(float, float);

static inline QW Negate(QW v)
{
    VectorHolder scale = VectorHolderFromFloat(-1.0f);
    return VectorScaleX(v, scale.m_q);
}

extern "C" void bevy_player_input_from_pad_cm(SLY *psly)
{
    RadNormalize(psly->pjoy->radStick - RadYawSo(psly));
    BuildJtTargetList(D_3DD490, psly, 0xFFFF);
    UpdateJtBinocInput(psly);
    UpdateJtStateTransitions(psly);
    UpdateJtCaneInput(psly);
    switch (psly->jts) {
    case 0:
    case 1:
        break;
    case 4:
    case 9: {
        ASEGA *pasega = (ASEGA *)psly->field_0x1030;
        psly->velGoal = g_2a2dd0;
        if (pasega) {
            ASEGCHN *pchn = PchnFindAseg(pasega->paseg, psly, 1, 1);
            if (pchn) {
                VECTORQUAD vel;
                pchn->panim->GetValues(pasega->tLocal, pasega->svtLocal, 0, &vel.v.x);
                psly->velGoal = Negate(vel.q);
            }
        }
        break;
    }
    case 3:
        UpdateJtActiveHang__FP2JTP3JOY(psly);
        break;
    case 2:
        bevy_player_p18_gadget_glide_steer((JMPSTEER *)psly->PvJmp());
        break;
    case 7:
        UpdateAttachMotion((ATTACH *)psly->PvAttach());
        break;
    case 6:
        bevy_player_p25_137218((JTHOLDER *)psly->PvPart1FF0());
        break;
    case 10:
        SetJtGoalVelocityFromStick(psly, (BLENDENTRY *)psly->blendB, psly->field_0x1BC0, psly->pjoy->radStick, psly->pjoy->uStick);
        break;
    case 11:
        UpdateJtFocusLook(psly);
        break;
    case 12:
        SetRunBlendU((RUNBL *)psly->PvPart1C30(), psly->pjoy->uStick);
        SetStepRadTarget(psly, psly->pjoy->radStick);
        break;
    case 5:
        switch (psly->field_0x18D0) {
        case 4:
            if (psly->field_0x10DC)
                TurnStepToLo(psly, psly->field_0x10DC);
            break;
        case 5:
            SetJtGoalVelocityFromStick(psly, (BLENDENTRY *)psly->blendA, psly->field_0x14D0, psly->pjoy->radStick, psly->pjoy->uStick);
            break;
        case 8:
        case 9: {
            VECTORQUAD dir;
            dir.q = ComputePolarOffset(psly->pjoy->radStick + 3.14159265f, psly->pjoy->uStick * D_002BF3C0, 0.0f);
            psly->velGoal = bevy_camera_follow_track_heading_weight(0, psly, dir.q);
            break;
        }
        }
        break;
    case 16:
        if (FGadgetAcquired(0x1C)) {
            func_0018E1E0(psly);
        } else if (psly->field_0x1D2C) {
            ASEGCHN *pchn = PchnFindAseg((ASEG *)psly->field_0x1D1C, psly, 1, 1);
            if (pchn) {
                VECTORQUAD vel;
                ASEGA *pasega = (ASEGA *)psly->field_0x1030;
                pchn->panim->GetValues(pasega->tLocal, pasega->svtLocal, 0, &vel.v.x);
                psly->velGoal = Negate(vel.q);
            }
        }
        break;
    case 19: {
        ASEGA *pasega = (ASEGA *)psly->field_0x1030;
        QW vel = VelLoFromAsega(pasega->tLocal, psly, pasega);
        psly->velGoal = Negate(vel);
        break;
    }
    case 20: {
        ASEGA *pasega = (ASEGA *)psly->field_0x1030;
        QW vel = VelLoFromAsega(pasega->tLocal, psly, pasega);
        psly->velGoal = Negate(vel);
        SetAsegaSpeed((ASEGA *)psly->field_0x1030, psly->pjoy->uStick);
        SetStepRadTarget(psly, psly->pjoy->radStick);
        break;
    }
    case 17: {
        ASEGA *pasega = (ASEGA *)psly->field_0x1030;
        QW vel = VelLoFromAsega(pasega->tLocal, psly, pasega);
        psly->velGoal = Negate(vel);
        if (psly->pjoy->uStick > 0.0f)
            SetStepRadTarget(psly, psly->pjoy->radStick);
        break;
    }
    case 24: {
        DrainJtPower(psly, D_002BF3C4);
        if (psly->field_0x18D0 == 12) {
            float dRad = RadNormalize(RadYawSo(psly) - psly->radHeading);
            if (__builtin_fabsf(dRad) < D_FLT_002BF3C8)
                SetJtState(psly, 0x18, 0xD);
        } else {
            SetStepRadTarget(psly, psly->pjoy->radStick);
        }
        QW angular = psly->Slot34();
        float uSpin = GLimitAbs(LaneZInGeneralRegister(angular) / (psly->smpSpin[0] * D_002BF35C), 1.0f);
        float gBlend = D_002BF3CC * uSpin;
        psly->field_0x2014 = GMax(0.0f, gBlend);
        psly->field_0x202C = GMax(0.0f, -gBlend);
        psly->field_0x2020 = 1.0f - __builtin_fabsf(gBlend);
        ReblendAsegbl((ASEGBL *)psly->field_0x2038);
        break;
    }
    }
    UpdateZapPost((JTZAP *)psly->PvZap());
    UpdateJtSafePoints(psly);
    if (psly->field_0x1310 && FAsegaGone(psly->field_0x1310)) {
        ReleaseAsegaHandle(&psly->field_0x1310);
        psly->field_0x1314 = -1;
    }
}
