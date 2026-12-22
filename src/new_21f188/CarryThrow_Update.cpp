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

extern "C" {
QW PosLoWorld(void *);
int FGadgetAcquired(int);
QW SetVectorCylind__FP6VECTORfff(float rad, float sXY, float sZ);
void DecomposeCylind(QW vec, float *prad, float *psXY, float *psZ);
float GLimitLm__FP2LMf(LM *, float);
void CarryThrow_UpdateArc(CARRYTHROW *, int);
void CarryThrow_SetState(CARRYTHROW *, int);
float atan2f(float, float);
float RadYawSo(void *);
float RadNormalize__Ff(float);
void ReblendAsegbl(void *);
int FAsegaGone(ASEGA *);
int FIsBasicDerivedFrom(void *, int);
int FButtonPressedWithin(JOY *, int, float);
void func_00136530(BENTLEY *, int);
CHN *PchnFindAseg(void *, void *, int, int);
extern BENTLEY *g_2dd5bc;
extern float D_002C40E0;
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
    case 4:
    case 5:
    case 6: {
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
            LM lmReach = *(LM *)&pcarry->field_0x1C;
            if (FGadgetAcquired(0x24))
                lmReach.gMax *= D_002C40E0;
            VECTORQW offset;
            offset.q = VectorSub(pcarry->cameraAnchor.q, posOwner);
            offset.f[2] = 0.0f;
            float radAim;
            float sAim;
            QW offsetFlat = offset.q;
            float dz = offset.f[2];
            offset.q = VectorAdd(offsetFlat, SetVectorCylind__FP6VECTORfff(pjoy->radStick, pjoy->uStick * g_2dded0.dt * pcarry->field_0x28, dz));
            DecomposeCylind(offset.q, &radAim, &sAim, 0);
            sAim = GLimitLm__FP2LMf(&lmReach, sAim);
            offset.q = SetVectorCylind__FP6VECTORfff(radAim, sAim, dz);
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
        case 0: {
            VECTORQW offset;
            offset.q = VectorSub(PosLoWorld(pcarry->pso), posOwner);
            float radTarget = atan2f(offset.f[1], offset.f[0]);
            float rad = RadNormalize__Ff(radTarget - RadYawSo(pcarry->pjtOwner));
            if (rad > pcarry->field_0x14) {
                CarryThrow_SetState(pcarry, 2);
            } else if (rad < -pcarry->field_0x14) {
                CarryThrow_SetState(pcarry, 1);
            } else {
                float u = rad / pcarry->field_0x14 * 0.5f + 0.5f;
                f32 *aweight = (f32 *)pcarry->ablHold; /* EnsureAsegBlendDynamic: 3 weights a segment */
                aweight[3] = u;
                aweight[0] = 1.0f - u;
                ReblendAsegbl(pcarry->pasegblHold);
            }
            break;
        }
        case 1:
        case 2:
            if (!pasega || FAsegaGone(pasega))
                CarryThrow_SetState(pcarry, 0);
            break;
        case 3:
            if (!pasega || FAsegaGone(pasega)) {
                if (g_2dd5bc->state == 8)
                    CarryThrow_SetState(pcarry, 4);
                else
                    CarryThrow_SetState(pcarry, 0);
            }
            break;
        case 4:
        case 5:
        case 6:
            if (FIsBasicDerivedFrom(pcarry->pso, 0x64) && ((GADGETOBJ *)pcarry->pso)->field_0x158 != -1) {
                pcarry->pjtOwner->SetMode(0);
                break;
            }
            if (FButtonPressedWithin(pjoy, 0xC0, 0.1f)) {
                CarryThrow_SetState(pcarry, 7);
                break;
            }
            if (FButtonPressedWithin(pjoy, 0x30, 0.1f)) {
                if (pcarry->pasegblHold)
                    CarryThrow_SetState(pcarry, 0);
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
                CarryThrow_SetState(pcarry, 4);
                break;
            }
            if (pcarry->state == 4) {
                VECTORQW offset;
                offset.q = VectorSub(pcarry->cameraAnchor.q, posOwner);
                float radTarget = atan2f(offset.f[1], offset.f[0]);
                float rad = RadNormalize__Ff(radTarget - RadYawSo(pcarry->pjtOwner));
                if (rad > pcarry->field_0x18)
                    CarryThrow_SetState(pcarry, 6);
                else if (rad < -pcarry->field_0x18)
                    CarryThrow_SetState(pcarry, 5);
            }
            break;
        case 7:
            if (!pasega || FAsegaGone(pasega)) {
                if (pcarry->pasegblHold)
                    CarryThrow_SetState(pcarry, 0);
                else
                    pcarry->pjtOwner->SetMode(0);
            }
            break;
        }
        if (pcarry->state == state || pcarry->state == -1)
            break;
    }

    if (pcarry->pjtOwner->fLock == 1) {
        ASEGA *pasega = (ASEGA *)pcarry->pjtOwner->field_0x1030;
        CHN *pchn = pasega ? PchnFindAseg(pasega->paseg, pcarry->pjtOwner, 6, 1) : 0;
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
