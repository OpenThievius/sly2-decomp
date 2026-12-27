// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "vectorquad.h"
#include "joy.h"
#include "asega.h"
#include "clock.h"
extern "C" {
struct JT;
void BuildJtTargetList(void *pv, JT *pjt, int grf);
s32 FAsegaGone(ASEGA *asega);
int FPoxaPairInteracts(void *, void *, void *);
void MoveMurrayAttack(MURRAY *pmurray);
void RecalcSwOxfFilterForObject(void *, void *);
void ReleaseAsegaHandle(ASEGA **ppasega);
void SetAsegaSpeed(void *, float);
void SetRunBlendU(void *, float);
void SetSmaMask(int, int);
struct STEP;
void SetStepRadTarget(STEP *pstep, float rad);
void UpdateAttachMotion(void *);
void UpdateJt();
void UpdateMurrayActive(MURRAY *pmurray);
void UpdateMurrayBinoc(MURRAY *pmurray);
void UpdateMurrayStandOn(MURRAY *pmurray);
void UpdateRunBlendFootsteps(void *);
void UpdateZapPost(void *);
void bevy_player_p18_gadget_glide_steer(void *);
void func_0012D108(int, QW);
struct JT;
int func_001430C8(JT *pjt);
void func_001B90B8(MURRAY *pmurray);
QW func_00204E38(void *, void *, float);
extern char B_003DD490;
extern QW D_002C08F0;
extern float D_FLT_002C08E4;
extern QW RO_002A2DE0;
}

static inline void SetVelGoalReversed(MURRAY *pmurray, QW v)
{
    VECTORQUAD scale;
    scale.q = VectorFromFloat(-1.0f);
    pmurray->velGoal = VectorScaleX(v, scale.q);
}

extern "C" void UpdateMurray(MURRAY *pmurray)
{
    UpdateJt();
    if (((pmurray->grfo >> 0x3C) & 1) == 0)
        return;
    if (pmurray->field_0x190C != 0 && FAsegaGone(pmurray->field_0x190C) != 0)
        ReleaseAsegaHandle(&pmurray->field_0x190C);
    BuildJtTargetList(&B_003DD490, pmurray, 0xF8FA);
    UpdateMurrayBinoc(pmurray);
    UpdateMurrayActive(pmurray);
    switch (pmurray->state) {
    case MURRAYS_Stand:
        SetSmaMask((int)pmurray->field_0x1034, func_001430C8(pmurray));
        break;
    case MURRAYS_Run:
        SetStepRadTarget(pmurray, pmurray->pjoy->radStick);
        SetRunBlendU(pmurray->runBlendA, 1.0f);
        UpdateRunBlendFootsteps(pmurray->runBlendA);
        break;
    case 10:
        SetStepRadTarget(pmurray, pmurray->pjoy->radStick);
        SetRunBlendU(pmurray->runBlendC, pmurray->pjoy->uStick);
        UpdateRunBlendFootsteps(pmurray->runBlendC);
        break;
    case MURRAYS_Jump:
        bevy_player_p18_gadget_glide_steer(pmurray->PvJmp());
        break;
    case MURRAYS_Attach:
        UpdateAttachMotion(pmurray->PvAttach());
        break;
    case MURRAYS_Attack:
        MoveMurrayAttack(pmurray);
        break;
    case 12:
        func_001B90B8(pmurray);
        break;
    case 17: {
        ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
        SetVelGoalReversed(pmurray, func_00204E38(pmurray, pasega, pasega->tLocal));
        break;
    }
    case 18: {
        ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
        QW velocity = func_00204E38(pmurray, pasega, pasega->tLocal);
        VectorHolder scale = VectorHolderFromFloat(-1.0f);
        pmurray->velGoal = VectorScaleX(velocity, scale.m_q);
        SetAsegaSpeed(pmurray->field_0x1030, pmurray->pjoy->uStick);
        SetStepRadTarget(pmurray, pmurray->pjoy->radStick);
        break;
    }
    }
    UpdateMurrayStandOn(pmurray);
    UpdateZapPost(pmurray->PvZap());
    if (pmurray->psoDropped != 0 && pmurray->field_0x1434 + 0.1f < g_2dded0.t) {
        void *poxaDropped = pmurray->psoDropped->poxa;
        if (poxaDropped == 0 || FPoxaPairInteracts(&B_003DD490, pmurray->poxa, poxaDropped) == 0)
            pmurray->psoDropped = 0;
        if (pmurray->psoDropped == 0)
            RecalcSwOxfFilterForObject(&B_003DD490, pmurray);
    }
    if (pmurray->field_0x1ACC != 0) {
        if (g_2dded0.t - pmurray->field_0x1AC8 < D_FLT_002C08E4)
            func_0012D108(pmurray->field_0x1ACC, D_002C08F0);
        else
            func_0012D108(pmurray->field_0x1ACC, RO_002A2DE0);
    }
}
