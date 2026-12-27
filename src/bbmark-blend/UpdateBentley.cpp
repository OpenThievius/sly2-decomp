// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "bentley.h"
#include "asega.h"
#include "clock.h"
#include "clq.h"
#include "joy.h"

struct SW;
extern "C" {
struct JT;
void BuildJtTargetList(void *pv, JT *pjt, int grf);
float GLimitAbs__Fff(float, float);
float RadNormalize__Ff(float);
void SetAsegaSpeed(ASEGA *, float);
struct RUNBL;
void SetRunBlendU(RUNBL *prunbl, float u);
struct SMA;
void SetSmaMask(SMA *psma, s32 mask);
void SetStepRadTarget(STEP *, float);
QW ComputePolarOffset(float, float, float);
void SolvePlainBlendWeights(JT *, BLENDENTRY *, void *);
struct ATTACH;
void UpdateAttachMotion(ATTACH *pattach);
void UpdateBentleyActive(BENTLEY *);
void UpdateBentleyBinoc(BENTLEY *);
void UpdateJt(JT *pjt, float dt);
struct RUNBLEND;
void UpdateRunBlendFootsteps(RUNBLEND *prunblend);
struct JTZAP;
void UpdateZapPost(JTZAP *pzap);
struct JMPSTEER;
void bevy_player_p18_gadget_glide_steer(JMPSTEER *pjmp);
void func_00135EB0(BENTLEY *);
int func_001430C8(JT *);
void func_002046F0(void *pstep, void *plo);
QW func_00204E38(float t, void *plo, ASEGA *asega);
extern SW B_003DD490;
extern float D_FLT_002BC934;
extern CLQ D_FLT_002BC940;
extern CLQ D_FLT_002BC950;
extern float D_FLT_002BC960;
extern LM g_2bbb60;
}

static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

static inline float GLimitLm(LM *plm, float g)
{
    float gMin = plm->gMin;
    float gMax = plm->gMax;
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

/* v in the frame of the rotation *pmat */
// steer-ok: retail computes the address of matHeading once for its three rows; RowDots on the rows directly scores 32
static inline QW RotateIntoMatrix(const MATRIX3Q *pmat, QW v)
{
    return RowDots(pmat->row[0], pmat->row[1], pmat->row[2], v);
}

/* Bentley's update: after the shared player update and his state machine, each state sets the goal velocity and heading */
extern "C" void UpdateBentley(BENTLEY *self, float dt)
{
    UpdateJt(self, dt);
    if (((self->grfo >> 0x3C) & 1) == 0)
        return;
    BuildJtTargetList(&B_003DD490, self, 0xF8FE);
    UpdateBentleyBinoc(self);
    UpdateBentleyActive(self);
    switch (self->state) {
    case 0:
        if (self->field_0x181C)
            SetStepRadTarget(self, D_FLT_002BC934);
        else
            SetSmaMask((SMA *)self->field_0x1034, func_001430C8(self));
        break;
    case 1: {
        void *prunbl = self->PvBlendState1();
        SetStepRadTarget(self, self->pjoy->radStick);
        SetRunBlendU((RUNBL *)prunbl, 1.0f);
        UpdateRunBlendFootsteps((RUNBLEND *)prunbl);
        break;
    }
    case 7: {
        void *prunbl = self->PvBlendState7();
        SetStepRadTarget(self, self->pjoy->radStick);
        SetRunBlendU((RUNBL *)prunbl, self->pjoy->uStick);
        UpdateRunBlendFootsteps((RUNBLEND *)prunbl);
        break;
    }
    case 2:
        bevy_player_p18_gadget_glide_steer((JMPSTEER *)self->PvJmp());
        break;
    case 3:
        UpdateAttachMotion((ATTACH *)self->PvAttach());
        break;
    case 5: {
        func_002046F0(self, self->field_0x10DC);
        JOY *pjoy = self->pjoy;
        float speed = LaneX(SqrtX(SquaredLengthXy(self->aentryBlendA[1].vel)));
        QW goal = ComputePolarOffset(pjoy->radStick + 3.1415927f,
                                                pjoy->uStick * speed * ((ASEGA *)self->field_0x1030)->svtLocal, 0.0f);
        self->velGoal = goal;
        QW local = RotateIntoMatrix(&self->matHeading, goal);
        self->field_0x1038 = -1;
        self->velGoal = local;
        SolvePlainBlendWeights(self, self->aentryBlendA, self->pasegBlendA);
        break;
    }
    case 6:
        if (self->field_0x16B0 == 1) {
            float uSpeed = GLimitLm(&g_2bbb60, GEvaluateClq(&D_FLT_002BC940, self->pjoy->uStick));
            float uTurn = GLimitLm(&g_2bbb60, GEvaluateClq(&D_FLT_002BC950, self->pjoy->uStick));
            if (self->pjoy->uStick > 0.0f) {
                float dRad = RadNormalize__Ff(self->pjoy->radStick - self->radHeading);
                SetStepRadTarget(self, self->radHeading + GLimitAbs__Fff(dRad, uTurn * D_FLT_002BC960 * g_2dded0.dt));
            }
            float speed = LaneX(SqrtX(SquaredLengthXy(self->aentryBlendB[1].vel)));
            QW goal = ComputePolarOffset(self->pjoy->radStick + 3.1415927f,
                                                    uSpeed * speed * ((ASEGA *)self->field_0x1030)->svtLocal, 0.0f);
            self->velGoal = goal;
            QW local = RotateIntoMatrix(&self->matHeading, goal);
            self->field_0x1038 = -1;
            self->velGoal = local;
            SolvePlainBlendWeights(self, self->aentryBlendB, self->pasegBlendB);
        }
        break;
    case 10: {
        ASEGA *pasega = (ASEGA *)self->field_0x1030;
        QW velocity = func_00204E38(pasega->tLocal, self, pasega);
        VectorHolder scale = VectorHolderFromFloat(-1.0f);
        self->velGoal = VectorScaleX(velocity, scale.m_q);
        break;
    }
    case 11: {
        ASEGA *pasega = (ASEGA *)self->field_0x1030;
        QW velocity = func_00204E38(pasega->tLocal, self, pasega);
        VectorHolder scale = VectorHolderFromFloat(-1.0f);
        self->velGoal = VectorScaleX(velocity, scale.m_q);
        SetAsegaSpeed((ASEGA *)self->field_0x1030, self->pjoy->uStick);
        SetStepRadTarget(self, self->pjoy->radStick);
        break;
    }
    case 14: {
        ASEGA *pasega = (ASEGA *)self->field_0x1030;
        QW velocity = func_00204E38(pasega->tLocal, self, pasega);
        VectorHolder scale = VectorHolderFromFloat(-1.0f);
        self->velGoal = VectorScaleX(velocity, scale.m_q);
        SetStepRadTarget(self, self->pjoy->radStick);
        break;
    }
    }
    func_00135EB0(self);
    UpdateZapPost((JTZAP *)self->PvZap());
}
