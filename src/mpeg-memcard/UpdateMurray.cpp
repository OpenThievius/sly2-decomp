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
void UpdateJt(JT *pjt, float dt);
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
void SetAct1Target(LOOKATGOAL *plookat, QW pos);
struct JT;
int func_001430C8(JT *pjt);
void MoveMurrayCharge(MURRAY *pmurray);
QW VelLoFromAsega(float t, void *plo, ASEGA *asega);
extern char g_sw;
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

extern "C" void UpdateMurray(MURRAY *pmurray, float dt)
{
    UpdateJt(pmurray, dt);
    if (((pmurray->grfo >> 0x3C) & 1) == 0)
        return;
    if (pmurray->field_0x190C != 0 && FAsegaGone(pmurray->field_0x190C) != 0)
        ReleaseAsegaHandle(&pmurray->field_0x190C);
    BuildJtTargetList(&g_sw, pmurray, 0xF8FA);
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
        MoveMurrayCharge(pmurray);
        break;
    case 17: {
        ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
        SetVelGoalReversed(pmurray, VelLoFromAsega(pasega->tLocal, pmurray, pasega));
        break;
    }
    case 18: {
        ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
        QW velocity = VelLoFromAsega(pasega->tLocal, pmurray, pasega);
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
        if (poxaDropped == 0 || FPoxaPairInteracts(&g_sw, pmurray->poxa, poxaDropped) == 0)
            pmurray->psoDropped = 0;
        if (pmurray->psoDropped == 0)
            RecalcSwOxfFilterForObject((SW *)&g_sw, pmurray);
    }
    if (pmurray->field_0x1ACC != 0) {
        if (g_2dded0.t - pmurray->field_0x1AC8 < D_FLT_002C08E4)
            SetAct1Target((LOOKATGOAL *)pmurray->field_0x1ACC, D_002C08F0);
        else
            SetAct1Target((LOOKATGOAL *)pmurray->field_0x1ACC, RO_002A2DE0);
    }
}
