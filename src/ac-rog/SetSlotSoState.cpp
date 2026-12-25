// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "slotso.h"
#include "clock.h"
#include "crv.h"
#include "sw.h"
#include "xf.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct DIFFICULTY;
struct AMB;

/* the position in the object's own space where its prize appears: read here only, at 0x240 inside SLOTSO */
struct SLOTSOPRIZEVIEW {
    u8 unknown_0x0[0x240];
    /* 0x240 */ QW posPrize;
};

union VU_SCALE { QW q; VECTOR v; };

extern SW B_003DD490;
extern DIFFICULTY B_002DE578;
extern QW g_2a2da0;
extern QW g_2a2dd0;

extern "C" {
void SetXfKind(SO *, XF *, int);
void InvalidateXfSegment(SO *, XF *);
void func_0022C818(SO *, XF *);
float GRandInRange(float, float);
void ConvertOffsetToSpherical(QW, float *, float *, float *);
void SetSlotSoHeading(SLOTSO *, f32);
void SetSlotSoSmp(SLOTSO *, float);
QW PosLoWorld(LO *);
void FindCrvClosestPointAll(CRV *, QW, void *, QW *, void *, float *, float *);
f32 bevy_player_p5_target_1e77e8(CRV *);
float SMaxCrv(CRV *);
LO *func_001C4AF8(SW *, QW);
AMB *NewEmitter(int);
void SetEmitterUnpositioned(AMB *, LO *);
void SetAmbPos(AMB *, QW);
QW ConvertAloPos(LO *, LO *, QW);
void OnDifficultyBreak(DIFFICULTY *, QW, int, int, void *);
void ApplyAsegToHandle(ASEG *, SO *, float, float, int, ACT **);
}

/* a normalized direction, or `fallback` when the vector is shorter than 0.0001 */
static inline void NormalizeOrFallback(QW *presult, const QW &vector, const QW &fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneX(length) < 0.0001f)
        *presult = fallback;
    else
        *presult = ScaleByReciprocalX(vector, length);
}

extern "C" void SetSlotSoState(SLOTSO *pso, int state)
{
    if (pso->state == state)
        return;
    switch (pso->state) {
    case -1:
    case 0:
    case 2:
    case 3:
        SetXfKind(pso, pso->pxfAngular, pso->kindAngular);
        InvalidateXfSegment(pso, pso->pxfAngular);
        break;
    }
    switch (state) {
    case 0: {
        pso->Slot35(g_2a2dd0);
        func_0022C818(pso, pso->pxfAngular);
        float now = g_2dded0.t;
        pso->tNext = now + GRandInRange(pso->field_0x158, pso->field_0x15C);
        break;
    }
    case 1: {
        pso->SetGrfField(4);
        float now = g_2dded0.t;
        pso->tNext = now + GRandInRange(pso->field_0x160, pso->field_0x164);
        break;
    }
    case 2: {
        float radHeading;
        float scale = -1.0f;
        pso->duWander *= scale;
        QW forward = pso->PmatWorld()->row[0];
        ConvertOffsetToSpherical(VectorScaleX(forward, VectorHolderFromFloat(scale).m_q), &radHeading, 0, 0);
        SetSlotSoHeading(pso, radHeading);
        pso->Slot35(g_2a2dd0);
        SetXfKind(pso, pso->pxfAngular, 1);
        InvalidateXfSegment(pso, pso->pxfAngular);
        break;
    }
    case 3:
        pso->Slot35(g_2a2dd0);
        SetSlotSoSmp(pso, pso->smp.scale * 2.0f);
        SetXfKind(pso, pso->pxfAngular, 1);
        InvalidateXfSegment(pso, pso->pxfAngular);
        break;
    case 4: {
        VU_SCALE posFrom, posTo, offset, velocity;
        posFrom.q = PosLoWorld(pso);
        if (pso->pcrvFlee) {
            float sClosest;
            FindCrvClosestPointAll(pso->pcrvFlee, posFrom.q, 0, &posTo.q, 0, &pso->uWander, &sClosest);
            pso->duWander = bevy_player_p5_target_1e77e8(pso->pcrvFlee);
            float dtApproach = LaneX(SqrtX(SquaredLength(VectorSub(posFrom.q, posTo.q)))) / pso->field_0x1D0;
            pso->tFade = g_2dded0.t + dtApproach + (SMaxCrv(pso->pcrvFlee) - sClosest) / pso->field_0x1D0 - pso->dtFade;
        } else {
            LO *ploNearest = func_001C4AF8(&B_003DD490, posFrom.q);
            posTo.q = posFrom.q;
            posFrom.q = PosLoWorld(ploNearest);
            pso->tFade = g_2dded0.t + 2.0f;
        }
        offset.q = VectorSub(posTo.q, posFrom.q);
        offset.v.z = 0.0f;
        QW direction;
        QW fallback = g_2a2da0;
        NormalizeOrFallback(&direction, offset.q, fallback);
        velocity.q = VectorScaleX(direction, VectorHolderFromMemory(pso->field_0x1D0).m_q); // retail: lw $v0,0x1D0($s1); qmtc2.ni $v0
        pso->Slot35(velocity.q);
        pso->SetGrfField(4);
        break;
    }
    case 5: {
        AMB *pamb = NewEmitter(0x14);
        SetEmitterUnpositioned(pamb, 0);
        SetAmbPos(pamb, PosLoWorld(pso));
        OnDifficultyBreak(&B_002DE578, ConvertAloPos(pso, 0, ((SLOTSOPRIZEVIEW *)pso)->posPrize), pso->field_0x230, -100, pso);
        pso->Remove();
        break;
    }
    }
    pso->state = state;
    pso->tState = g_2dded0.t;
    if (state != 2)
        ApplyAsegToHandle(pso->aslot[state].paseg, pso, 0.0f, 1.0f, pso->aslot[state].def | 1, &pso->pactAnim);
}
