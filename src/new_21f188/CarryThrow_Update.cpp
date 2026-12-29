// SPDX-License-Identifier: GPL-3.0-or-later
#include "carrythrow.h"
#include "bentley.h"
#include "gadgetobj.h"
#include "asega.h"
#include "chn.h"
#include "clock.h"
#include "goals.h"
#include "joy.h"
#include "lm.h"
#include "vu0inline.h"
#include "ps2inline.h"
float GLimitLm(LM *range, float value);

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
int FGadgetAcquired(int);
QW ComputePolarOffset(float rad, float sXY, float sZ);
void ConvertOffsetToCylindrical(QW vec, float *prad, float *psXY, float *psZ);

void CarryThrow_UpdateArc(CARRYTHROW *, int);
void CarryThrow_SetState(CARRYTHROW *, int);
float atan2f(float, float);
float RadYawSo(struct SO *pso);
float RadNormalize__Ff(float);
void ReblendAsegbl(ASEGBL *pasegbl);
s32 FAsegaGone(ASEGA *asega);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
void func_00136530(BENTLEY *, int);
ASEGCHN *PchnFindAseg(ASEG *paseg, SO *pso, int dof, int fStripOnly);
extern BENTLEY *g_2dd5bc;
extern float g_rCarryThrowReachScale;
extern QW g_2a2dc0;
extern QW g_2a2da0;
extern QW g_2a2dd0;
}

/* the unit vector of `vector`, or the fallback when it is shorter than 0.0001 */
static inline QW NormalizeOrFallback(QW vector, QW fallback)
{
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

/* Updates the carry part: moves the aim point (the timed move, or the stick), then runs its state machine until the state stays */
extern "C" void CarryThrow_Update(CARRYTHROW *pcarry)
{
    JOY *pjoy = pcarry->pjtOwner->pjoy;
    QW posOwner = PosLoWorld(pcarry->pjtOwner);
    switch (pcarry->state) {
    case CARRYTHROWS_Aim:
    case CARRYTHROWS_AimTurnRight:
    case CARRYTHROWS_AimTurnLeft: {
        if (pcarry->fAimMoving) {
            float tEnd = pcarry->tAimStart + pcarry->dtAim;
            if (tEnd <= g_2dded0.t) {
                pcarry->fAimMoving = 0;
                pcarry->cameraAnchor.q = pcarry->posAimEnd;
            } else {
                float u = (g_2dded0.t - pcarry->tAimStart) / (tEnd - pcarry->tAimStart);
                VectorHolder scaleStart = VectorHolderFromFloat(1.0f - u);
                VectorHolder scaleEnd = VectorHolderFromFloat(u);
                pcarry->cameraAnchor.q = BlendX(scaleStart.m_q, pcarry->posAimStart, scaleEnd.m_q, pcarry->posAimEnd);
            }
        } else {
            LM lmReach = pcarry->lmReach;
            if (FGadgetAcquired(0x24))
                lmReach.gMax *= g_rCarryThrowReachScale;
            VECTORQW offset;
            offset.q = VectorSub(pcarry->cameraAnchor.q, posOwner);
            offset.f[2] = 0.0f;
            float radAim;
            float sAim;
            QW offsetFlat = offset.q;
            float dz = offset.f[2];
            offset.q = VectorAdd(offsetFlat, ComputePolarOffset(pjoy->radStick, pjoy->uStick * g_2dded0.dt * pcarry->svAim, dz));
            ConvertOffsetToCylindrical(offset.q, &radAim, &sAim, 0);
            sAim = GLimitLm(&lmReach, sAim);
            offset.q = ComputePolarOffset(radAim, sAim, dz);
            pcarry->cameraAnchor.q = VectorAdd(posOwner, offset.q);
        }
        CarryThrow_UpdateArc(pcarry, 1);
        break;
    }
    }

    int state;
    for (;;) {
        state = pcarry->state;
        ASEGA *pasega = (ASEGA *)pcarry->pjtOwner->field_0x1030;
        switch (state) {
        case CARRYTHROWS_Hold: {
            VECTORQW offset;
            offset.q = VectorSub(PosLoWorld(pcarry->pso), posOwner);
            float radTarget = atan2f(offset.f[1], offset.f[0]);
            float rad = RadNormalize__Ff(radTarget - RadYawSo(pcarry->pjtOwner));
            if (rad > pcarry->radTurnHold) {
                CarryThrow_SetState(pcarry, CARRYTHROWS_TurnLeft);
            } else if (rad < -pcarry->radTurnHold) {
                CarryThrow_SetState(pcarry, CARRYTHROWS_TurnRight);
            } else {
                float u = rad / pcarry->radTurnHold * 0.5f + 0.5f;
                pcarry->agHold[3] = u;
                pcarry->agHold[0] = 1.0f - u;
                ReblendAsegbl((ASEGBL *)pcarry->pasegblHold);
            }
            break;
        }
        case CARRYTHROWS_TurnRight:
        case CARRYTHROWS_TurnLeft:
            if (!pasega || FAsegaGone(pasega))
                CarryThrow_SetState(pcarry, CARRYTHROWS_Hold);
            break;
        case CARRYTHROWS_PickUp:
            if (!pasega || FAsegaGone(pasega)) {
                if (g_2dd5bc->state == 8)
                    CarryThrow_SetState(pcarry, CARRYTHROWS_Aim);
                else
                    CarryThrow_SetState(pcarry, CARRYTHROWS_Hold);
            }
            break;
        case CARRYTHROWS_Aim:
        case CARRYTHROWS_AimTurnRight:
        case CARRYTHROWS_AimTurnLeft:
            if (FIsBasicDerivedFrom(pcarry->pso, 0x64) && ((GADGETOBJ *)pcarry->pso)->field_0x158 != -1) {
                pcarry->pjtOwner->SetMode(0);
                break;
            }
            if (FButtonPressedWithin(pjoy, JOYBTN_Cross | JOYBTN_Square, 0.1f)) {
                CarryThrow_SetState(pcarry, CARRYTHROWS_Throw);
                break;
            }
            if (FButtonPressedWithin(pjoy, JOYBTN_Triangle | JOYBTN_Circle, 0.1f)) {
                if (pcarry->pasegblHold)
                    CarryThrow_SetState(pcarry, CARRYTHROWS_Hold);
                else
                    pcarry->pjtOwner->SetMode(0);
                if (pcarry->pso == g_2dd5bc && ((BENTLEY *)pcarry->pso)->state == 8) {
                    VectorHolder scaleAway = VectorHolderMoveFloat(400.0f);
                    QW direction = RemoveComponent(VectorSub(PosLoWorld(pcarry->pso), PosLoWorld(pcarry->pjtOwner)), g_2a2dc0);
                    QW velocity = BlendX(scaleAway.m_q, NormalizeOrFallback(direction, g_2a2da0), VectorHolderFromFloat(600.0f).m_q, g_2a2dc0);
                    func_00136530(g_2dd5bc, 1);
                    g_2dd5bc->Slot35(velocity);
                }
                if (pcarry->ploDisplay)
                    pcarry->ploDisplay->Remove();
                return;
            }
            if (!pasega || FAsegaGone(pasega)) {
                CarryThrow_SetState(pcarry, CARRYTHROWS_Aim);
                break;
            }
            if (pcarry->state == CARRYTHROWS_Aim) {
                VECTORQW offset;
                offset.q = VectorSub(pcarry->cameraAnchor.q, posOwner);
                float radTarget = atan2f(offset.f[1], offset.f[0]);
                float rad = RadNormalize__Ff(radTarget - RadYawSo(pcarry->pjtOwner));
                if (rad > pcarry->radAimMax)
                    CarryThrow_SetState(pcarry, CARRYTHROWS_AimTurnLeft);
                else if (rad < -pcarry->radAimMax)
                    CarryThrow_SetState(pcarry, CARRYTHROWS_AimTurnRight);
            }
            break;
        case CARRYTHROWS_Throw:
            if (!pasega || FAsegaGone(pasega)) {
                if (pcarry->pasegblHold)
                    CarryThrow_SetState(pcarry, CARRYTHROWS_Hold);
                else
                    pcarry->pjtOwner->SetMode(0);
            }
            break;
        }
        if (pcarry->state == state || pcarry->state == CARRYTHROWS_Nil)
            break;
    }

    if (pcarry->pjtOwner->fLock == 1) {
        ASEGA *pasega = (ASEGA *)pcarry->pjtOwner->field_0x1030;
        CHN *pchn = pasega ? (CHN *)PchnFindAseg(pasega->paseg, pcarry->pjtOwner, 6, 1) : 0;
        if (pchn) {
            VECTORQW velocity;
            pchn->curve->Eval(pasega->tLocal, pasega->svtLocal, 0, &velocity.q);
            VECTOR *pvel = (VECTOR *)&pcarry->pjtOwner->velLock;
            float dz = velocity.f[2];
            pvel->x = 0.0f;
            pvel->y = 0.0f;
            pvel->z = dz;
        } else {
            pcarry->pjtOwner->velLock = g_2a2dd0;
        }
    }
}
