// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "sly.h"
#include "joy.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* JMP (include/jmp.h) as SetJmpState writes it: the fields jmp.h has no member for yet are named by offset */
struct JMPSTATE {
    /* 0x00 */ JT *pjt;
    /* 0x04 */ s32 kind;
    /* 0x08 */ s32 field_0x8;
    u8 unknown_0xC[0xC];
    /* 0x18 */ f32 field_0x18;
    /* 0x1C */ s32 state;
    u8 unknown_0x20[4];
    /* 0x24 */ s32 field_0x24;
    /* 0x28 */ s32 field_0x28;
    /* 0x2C */ s32 pending;
    u8 unknown_0x30[4];
    /* 0x34 */ f32 field_0x34;
    /* 0x38 */ f32 field_0x38;
    /* 0x3C */ f32 field_0x3C;
    /* 0x40 */ s32 field_0x40;
    /* 0x44 */ f32 field_0x44;
    /* 0x48 */ f32 field_0x48;
    /* 0x4C */ f32 field_0x4C;
    u8 unknown_0x50[0xB0 - 0x50];
    /* 0xB0 */ f32 field_0xB0;
    /* 0xB4 */ f32 field_0xB4;
    /* 0xB8 */ f32 field_0xB8;
    u8 unknown_0xBC[0x168 - 0xBC];
    /* 0x168 */ f32 field_0x168;
    /* 0x16C */ s32 field_0x16C;
    u8 unknown_0x170[4];
    /* 0x174 */ s32 field_0x174;
};

extern "C" {
void SetJmpBodyState(JMPSTATE *pjmp, int jmpbs, void *param);
QW GetJmpLaunchVelocity(JMPSTATE *pjmp, int kind);
void SetStepGravityRatio__FP4STEPf(STEP *pstep, float ratio);
QW SetVectorCylind__FP6VECTORfff(float rad, float sXY, float sZ);
void DecomposeCylind(QW vec, float *prad, float *psXY, float *psZ);
void func_00140C88(JT *pjt, int n);
int FIsBasicDerivedFrom(void *pv, int cid);
QW PosLoWorld(void *plo);
extern CLOCK g_2dded0;
extern const QW g_2a2dc0;
extern const QW D_002BF770;
extern const float D_FLT_002BF730;
extern const float D_FLT_002BF750;
extern const float D_FLT_002BF754;
extern const float D_FLT_002BF758;
extern const float D_FLT_002BF75C;
extern const float D_FLT_002BF760;
extern const float D_FLT_002BF764;
extern const float D_FLT_002BF768;
extern const float D_FLT_002BF76C;
}

extern "C" void SetJmpState(JMPSTATE *pjmp, int kind, int param, void *pvBody)
{
    if (kind != 6)
        pjmp->kind = kind;
    pjmp->field_0x8 = param;
    pjmp->pjt->SetMode(1);
    if (kind != 6) {
        pjmp->field_0x40 = 0;
        pjmp->field_0x44 = pjmp->field_0x48 = pjmp->field_0x4C = g_2dded0.t;
    }
    if (kind == 9) {
        JT *pjt = pjmp->pjt;
        pjmp->field_0x168 = pjt->field_0x260;
        SetStepGravityRatio__FP4STEPf(pjt, D_FLT_002BF750);
    }
    QW vel = GetJmpLaunchVelocity(pjmp, kind);
    QW push; // steered: unset local, case 17 reads retail's register left from the launch velocity; honest best 2
    pjmp->pjt->Slot35(vel);
    float tNow = g_2dded0.t; // steered: loads the time before pjmp->pjt (RHS-first); honest best 2
    *(float *)pjmp->pjt->field_0x131C = tNow;
    if (kind != 6)
        pjmp->field_0x18 = g_2dded0.t;

    switch (kind) {
    case 0:
        SetJmpBodyState(pjmp, 4, pvBody);
        pjmp->field_0x28 = 1;
        pjmp->field_0x24 = 0;
        pjmp->field_0x34 = 1.0f;
        pjmp->field_0x38 = 1.0f;
        break;
    case 11:
        SetJmpBodyState(pjmp, 4, pvBody);
        pjmp->field_0x24 = 1;
        pjmp->field_0x28 = 0;
        pjmp->field_0x34 = 1.0f;
        pjmp->field_0x38 = 1.0f;
        break;
    case 3: {
        JT *pjt = pjmp->pjt;
        if (pjt->pjoy->uStick < 0.2f) {
            pjmp->field_0x40 = 3;
            QW cylinder = SetVectorCylind__FP6VECTORfff(pjt->radHeading, D_FLT_002BF754, 0.0f);
            pjmp->pjt->Slot35(VectorAdd(vel, cylinder));
        }
        SetJmpBodyState(pjmp, 0, pvBody);
        pjmp->field_0x28 = 1;
        pjmp->field_0x34 = 1.0f;
        pjmp->field_0x38 = 0.6f;
        pjmp->field_0x24 = 0;
        break;
    }
    case 1:
    case 2:
    case 18:
        SetJmpBodyState(pjmp, 0, pvBody);
        pjmp->field_0x24 = 0;
        pjmp->field_0x28 = 1;
        pjmp->field_0x34 = 1.0f;
        pjmp->field_0x38 = 1.0f;
        break;
    case 9:
        SetJmpBodyState(pjmp, 0, pvBody);
        pjmp->field_0x24 = 0;
        pjmp->field_0x28 = 1;
        func_00140C88(pjmp->pjt, pjmp->field_0x16C);
        pjmp->field_0x38 = D_FLT_002BF758;
        pjmp->field_0x34 = D_FLT_002BF75C;
        pjmp->field_0x174 = 1;
        break;
    case 7:
        SetJmpBodyState(pjmp, 7, pvBody);
        pjmp->field_0x28 = 1;
        pjmp->field_0x24 = 0;
        pjmp->field_0x38 = 1.0f;
        pjmp->field_0x34 = 1.0f;
        break;
    case 8:
        SetJmpBodyState(pjmp, 5, pvBody);
        pjmp->field_0x24 = 0;
        pjmp->field_0x34 = 1.0f;
        pjmp->field_0x38 = 1.0f;
        pjmp->field_0x28 = 1;
        DecomposeCylind(vel, &pjmp->field_0xB0, &pjmp->field_0xB8, 0);
        pjmp->field_0xB4 = 1.0f;
        break;
    case 6: {
        int jmpbs = 2;
        int kindPrev = pjmp->kind;
        if (kindPrev < 15) {
            if (kindPrev >= 13)
                jmpbs = 3;
        }
        SetJmpBodyState(pjmp, jmpbs, pvBody);
        break;
    }
    case 14: {
        SetJmpBodyState(pjmp, 1, pvBody);
        pjmp->field_0x28 = 1;
        pjmp->field_0x24 = 0;
        pjmp->field_0x38 = D_FLT_002BF760;
        pjmp->field_0x34 = D_FLT_002BF764;
        JT *pjt = pjmp->pjt;
        if (pjt->pjoy->uStick < 0.2f) {
            pjmp->field_0x40 = 3;
            QW cylinder = SetVectorCylind__FP6VECTORfff(pjt->pjoy->radStick, D_FLT_002BF730 * D_FLT_002BF760, 0.0f);
            pjmp->pjt->Slot35(VectorAdd(vel, cylinder));
        }
        break;
    }
    case 13:
        SetJmpBodyState(pjmp, 1, pvBody);
        pjmp->field_0x28 = 1;
        pjmp->field_0x38 = D_FLT_002BF768;
        pjmp->field_0x34 = D_FLT_002BF76C;
        pjmp->field_0x24 = 0;
        break;
    case 10:
        pjmp->field_0x40 = -1;
        SetJmpBodyState(pjmp, 0x15, pvBody);
        pjmp->field_0x24 = 0;
        pjmp->field_0x28 = 0;
        pjmp->field_0x34 = 0.0f;
        pjmp->field_0x38 = 0.0f;
        break;
    case 12:
        SetJmpBodyState(pjmp, 1, pvBody);
        pjmp->field_0x40 = 3;
        pjmp->field_0x28 = 1;
        pjmp->field_0x24 = 0;
        pjmp->field_0x34 = 1.0f;
        pjmp->field_0x38 = 1.0f;
        break;
    case 16:
        SetJmpBodyState(pjmp, 4, pvBody);
        pjmp->field_0x24 = 0;
        pjmp->field_0x28 = 0;
        pjmp->field_0x34 = 1.0f;
        pjmp->field_0x38 = 1.0f;
        break;
    case 15:
        SetJmpBodyState(pjmp, 0, pvBody);
        pjmp->field_0x24 = 0;
        pjmp->field_0x28 = 0;
        pjmp->field_0x34 = 1.0f;
        pjmp->field_0x38 = 1.0f;
        break;
    case 17:
        if (pjmp->state == -1) {
            QW along = VectorScaleX(g_2a2dc0, DotProduct(push, g_2a2dc0));
            pjmp->pjt->Slot35(VectorAdd(VectorSub(push, along), D_002BF770));
            pjmp->field_0x28 = 1;
        }
        SetJmpBodyState(pjmp, 0x16, 0);
        pjmp->field_0x24 = 0;
        pjmp->pending = 0;
        pjmp->field_0x34 = 1.0f;
        pjmp->field_0x38 = 1.0f;
        break;
    }
    if (kind != 6) {
        if (kind != 0x11)
            pjmp->pending = pjmp->field_0x28;
        if (FIsBasicDerivedFrom(pjmp->pjt, 0x35))
            ((SLY *)pjmp->pjt)->field_0x18F0 = -1;
        pjmp->field_0x3C = LaneZ(PosLoWorld(pjmp->pjt));
    }
}
