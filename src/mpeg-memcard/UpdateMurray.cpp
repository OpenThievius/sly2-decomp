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
int FPoxaPairInteracts(void *psw, OXA *poxa, OXA *poxaOther);
void MoveMurrayAttack(MURRAY *pmurray);
struct SW;
void RecalcSwOxfFilterForObject(SW *world, SO *object);
void ReleaseAsegaHandle(ASEGA **ppasega);
void SetAsegaSpeed(ASEGA *asega, f32 speed);
struct RUNBL;
void SetRunBlendU(RUNBL *prunbl, float u);
void SetSmaMask(SMA *psma, s32 mask);
struct STEP;
void SetStepRadTarget(STEP *pstep, float rad);
struct ATTACH;
void UpdateAttachMotion(ATTACH *pattach);
void UpdateJt();
void UpdateMurrayActive(MURRAY *pmurray);
void UpdateMurrayBinoc(MURRAY *pmurray);
void UpdateMurrayStandOn(MURRAY *pmurray);
struct RUNBLEND;
void UpdateRunBlendFootsteps(RUNBLEND *prunblend);
struct JTZAP;
void UpdateZapPost(JTZAP *pzap);
struct JMPSTEER;
void bevy_player_p18_gadget_glide_steer(JMPSTEER *pjmp);
struct LOOKATGOAL;
void func_0012D108(LOOKATGOAL *plookat, QW pos);
struct JT;
int func_001430C8(JT *pjt);
void func_001B90B8(MURRAY *pmurray);
QW func_00204E38(float t, void *plo, ASEGA *asega);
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
        SetSmaMask((SMA *)pmurray->field_0x1034, func_001430C8(pmurray));
        break;
    case MURRAYS_Run:
        SetStepRadTarget(pmurray, pmurray->pjoy->radStick);
        SetRunBlendU((RUNBL *)pmurray->runBlendA, 1.0f);
        UpdateRunBlendFootsteps((RUNBLEND *)pmurray->runBlendA);
        break;
    case 10:
        SetStepRadTarget(pmurray, pmurray->pjoy->radStick);
        SetRunBlendU((RUNBL *)pmurray->runBlendC, pmurray->pjoy->uStick);
        UpdateRunBlendFootsteps((RUNBLEND *)pmurray->runBlendC);
        break;
    case MURRAYS_Jump:
        bevy_player_p18_gadget_glide_steer((JMPSTEER *)pmurray->PvJmp());
        break;
    case MURRAYS_Attach:
        UpdateAttachMotion((ATTACH *)pmurray->PvAttach());
        break;
    case MURRAYS_Attack:
        MoveMurrayAttack(pmurray);
        break;
    case 12:
        func_001B90B8(pmurray);
        break;
    case 17: {
        ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
        SetVelGoalReversed(pmurray, func_00204E38(pasega->tLocal, pmurray, pasega));
        break;
    }
    case 18: {
        ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
        QW velocity = func_00204E38(pasega->tLocal, pmurray, pasega);
        VectorHolder scale = VectorHolderFromFloat(-1.0f);
        pmurray->velGoal = VectorScaleX(velocity, scale.m_q);
        SetAsegaSpeed((ASEGA *)pmurray->field_0x1030, pmurray->pjoy->uStick);
        SetStepRadTarget(pmurray, pmurray->pjoy->radStick);
        break;
    }
    }
    UpdateMurrayStandOn(pmurray);
    UpdateZapPost((JTZAP *)pmurray->PvZap());
    if (pmurray->psoDropped != 0 && pmurray->field_0x1434 + 0.1f < g_2dded0.t) {
        OXA *poxaDropped = pmurray->psoDropped->poxa;
        if (poxaDropped == 0 || FPoxaPairInteracts(&B_003DD490, pmurray->poxa, poxaDropped) == 0)
            pmurray->psoDropped = 0;
        if (pmurray->psoDropped == 0)
            RecalcSwOxfFilterForObject((SW *)&B_003DD490, pmurray);
    }
    if (pmurray->field_0x1ACC != 0) {
        if (g_2dded0.t - pmurray->field_0x1AC8 < D_FLT_002C08E4)
            func_0012D108((LOOKATGOAL *)pmurray->field_0x1ACC, D_002C08F0);
        else
            func_0012D108((LOOKATGOAL *)pmurray->field_0x1ACC, RO_002A2DE0);
    }
}
