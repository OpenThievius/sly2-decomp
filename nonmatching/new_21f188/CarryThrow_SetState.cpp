// SPDX-License-Identifier: GPL-3.0-or-later
#include "carrythrow.h"
#include "bentley.h"
#include "gadgetobj.h"
#include "clock.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
/* CARRYTHROW with the fields carrythrow.h leaves unknown (the blends' weights: EnsureAsegBlendDynamic, 3 a segment) */
struct CARRYTHROWSTATE {
    /* 0x00 */ JT *pjtOwner;
    /* 0x04 */ s32 state;
    /* 0x08 */ f32 tState;          /* the clock when the state was entered */
    /* 0x0C */ LO *ploSource;       /* the object the carried one is compared with: same root, put away */
    /* 0x10 */ SO *pso;
    /* 0x14 */ f32 field_0x14;
    /* 0x18 */ f32 field_0x18;
    /* 0x1C */ f32 field_0x1C;
    /* 0x20 */ f32 field_0x20;
    /* 0x24 */ f32 field_0x24;
    /* 0x28 */ f32 field_0x28;
    u8 unknown_0x2C[0x4];
    /* 0x30 */ CARRYVECTOR omega;
    /* 0x40 */ f32 agHold[6];       /* the hold blend's weights */
    /* 0x58 */ void *pasegblHold;
    /* 0x5C */ void *pasegTurnRight; /* state 1 */
    /* 0x60 */ void *pasegTurnLeft; /* state 2 */
    /* 0x64 */ void *pasegPickUp;   /* state 3 */
    /* 0x68 */ f32 agAim[12];
    /* 0x98 */ void *pasegblAim;
    /* 0x9C */ void *pasegAimTurnRight; /* state 5 */
    /* 0xA0 */ void *pasegAimTurnLeft; /* state 6 */
    /* 0xA4 */ f32 agThrow[6];
    /* 0xBC */ void *pasegblThrow;
    /* 0xC0 */ CARRYVECTOR vecAim;
    /* 0xD0 */ CARRYVECTOR vecLaunch;
    /* 0xE0 */ CARRYVECTOR cameraAnchor;
    /* 0xF0 */ QW velocity;
    u8 unknown_0x100[0x28];
    /* 0x128 */ s32 fActive;        /* the aim point moves by itself */
    /* 0x12C */ GADGETOBJ *pdisplay;
    /* 0x130 */ f32 tArc;           /* the time the shown arc ends */
};
SLY2_OFFSET_CHECK(CARRYTHROWSTATE, tArc, 0x130);

extern "C" {
void Carry_Attach(void *, void *);
int FIsBasicDerivedFrom(void *, int);
void RecalcSwOxfFilterForObject(void *, void *);
float RadYawSo(void *);
void SetStepRadTarget(float, void *);
void SetStepRadTargetDir(void *, QW);
QW PosLoWorld(void *);
void func_00136530(void *, int);
void Carry_Detach(void *);
void FadeAloOut(float, void *);
void func_001A58D0(void *, int, int);
void ReblendAsegbl(void *);
QW ConvertAloPos(void *, void *, QW);
void CarryThrow_UpdateArc(void *, int);
void SpendJtGadgetPower(void *, int);
void RetractSmaRef(void *);
void ApplyAsegToHandle(void *, void *, int, void *, float, float);
extern BENTLEY *g_2dd5bc;
extern CLOCK g_2dded0;
extern SW B_003DD490;
extern QW g_2a2dd0;
extern QW g_2a2dc0;
extern QW g_2a2da0;
}

/* the unit vector of `vector`, or the fallback when it is shorter than 0.0001 */
static inline QW NormalizeOrFallback(QW vector, const QW &gfallback)
{
    QW fallback = gfallback;
    QW length = SqrtX(SquaredLength(vector));
    if (LaneX(length) < 0.0001f)
        vector = fallback;
    else
        vector = ScaleByReciprocalX(vector, length);
    return vector;
}

/* the part of `vector` across `normal` */
static inline QW RemoveComponent(QW vector, QW normal)
{
    return VectorSub(vector, VectorScaleX(normal, DotProduct(vector, normal)));
}

/* Enters a state of the carry part: leaves the old one, turns the player, then starts the state's animation; -1 lets the object go
   (Bentley is launched with a velocity of his own) */
extern "C" void CarryThrow_SetState(CARRYTHROWSTATE *pcarry, int state)
{
    if (state == pcarry->state)
        return;
    switch (pcarry->state) {
    case -1: {
        if (pcarry->pso != g_2dd5bc)
            Carry_Attach(pcarry->pjtOwner->PvAttachCarry(), pcarry->pso);
        if (FIsBasicDerivedFrom(pcarry->pso, 0x64))
            ((GADGETOBJ *)pcarry->pso)->SetState(0);
        VECTOR *pvelGoal = (VECTOR *)&pcarry->pjtOwner->velGoal;
        pvelGoal->z = 0.0f;
        pvelGoal->y = 0.0f;
        pvelGoal->x = 0.0f;
        break;
    }
    case 3:
        if (state != 4)
            g_2dd5bc->SetPlayable(1);
        break;
    }
    int statePrev = pcarry->state;
    pcarry->state = state;
    pcarry->tState = g_2dded0.t;
    RecalcSwOxfFilterForObject(&B_003DD490, pcarry->pjtOwner);
    switch (pcarry->state) {
    case -1:
        SetStepRadTarget(RadYawSo(pcarry->pjtOwner), pcarry->pjtOwner);
        pcarry->pjtOwner->fLock = 0;
        break;
    case 7:
        {
            QW posTarget = pcarry->cameraAnchor.q;
            SetStepRadTargetDir(pcarry->pjtOwner, VectorSub(posTarget, PosLoWorld(pcarry->pjtOwner)));
        }
        pcarry->pjtOwner->fLock = 0;
        break;
    default:
        pcarry->pjtOwner->velLock = g_2a2dd0;
        pcarry->pjtOwner->fLock = 1;
        break;
    }
    void *paseg = 0;
    int grfapl = 1;
    switch (pcarry->state) {
    case -1: {
        SO *pso = pcarry->pso;
        if (pso == g_2dd5bc && ((BENTLEY *)pso)->field_0x1800 == 0) {
            VectorHolder scaleDirection = VectorHolderMoveFloat(400.0f);
            QW posBentley = PosLoWorld(pso);
            QW direction = NormalizeOrFallback(RemoveComponent(VectorSub(posBentley, PosLoWorld(pcarry->pjtOwner)), g_2a2dc0), g_2a2da0);
            QW target = BlendX(scaleDirection.m_q, direction, VectorHolderFromFloat(600.0f).m_q, g_2a2dc0);
            func_00136530(g_2dd5bc, 1);
            g_2dd5bc->Slot35(target);
        } else {
            if (pso->psoParent == pcarry->ploSource->psoParent) {
                if (FIsBasicDerivedFrom(pso, 0x64)) {
                    ((GADGETOBJ *)pcarry->pso)->SetState(4);
                } else {
                    func_001A58D0(pcarry->pso, 0, 0xF);
                    FadeAloOut(0.25f, pcarry->pso);
                }
            }
        }
        Carry_Detach(pcarry->pjtOwner->PvAttachCarry());
        if (pcarry->pdisplay)
            pcarry->pdisplay->Remove();
        pcarry->pso = 0;
        return;
    }
    case 0:
        if (statePrev == 1 || statePrev == 2) {
            paseg = pcarry->pasegblHold;
        } else {
            pcarry->agHold[3] = 0.5f;
            pcarry->agHold[0] = 0.5f;
            ReblendAsegbl(pcarry->pasegblHold);
            paseg = pcarry->pasegblHold;
        }
        grfapl = 9;
        break;
    case 1:
        paseg = pcarry->pasegTurnRight;
        break;
    case 2:
        paseg = pcarry->pasegTurnLeft;
        break;
    case 3:
        paseg = pcarry->pasegPickUp;
        pcarry->pjtOwner->SetPlayable(1);
        break;
    case 4:
        if (pcarry->pdisplay) {
            *(s32 *)&pcarry->pdisplay->field_0x154 = 1;
            *(s32 *)((char *)pcarry->pdisplay + 0x160) = 0;
            pcarry->pdisplay->Add();
        }
        if (statePrev == 5 || statePrev == 6) {
            paseg = pcarry->pasegblAim;
        } else {
            pcarry->tArc = 0.0f;
            pcarry->cameraAnchor.q = ConvertAloPos(pcarry->pjtOwner, 0, pcarry->vecAim.q);
            CarryThrow_UpdateArc(pcarry, 0);
            paseg = pcarry->pasegblAim;
        }
        grfapl = 9;
        pcarry->fActive = 0;
        break;
    case 5:
        paseg = pcarry->pasegAimTurnRight;
        break;
    case 6:
        paseg = pcarry->pasegAimTurnLeft;
        break;
    case 7:
        paseg = pcarry->pasegblThrow;
        if (FIsBasicDerivedFrom(pcarry->pso, 0x64))
            SpendJtGadgetPower(pcarry->pjtOwner, ((GADGETOBJ *)pcarry->pso)->gadget);
        break;
    }
    RetractSmaRef(&pcarry->pjtOwner->field_0x1034);
    ApplyAsegToHandle(paseg, pcarry->pjtOwner, grfapl, &pcarry->pjtOwner->field_0x1030, 0.0f, 1.0f);
    pcarry->pjtOwner->Slot90();
    RecalcSwOxfFilterForObject(&B_003DD490, pcarry->pjtOwner);
}
