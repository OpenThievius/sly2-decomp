// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "slotso.h"
#include "clock.h"
#include "crv.h"
#include "sw.h"
#include "xf.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorquad.h"
#include "slotso_api.h"
#include "util_splice_bif_api.h"
struct ASEGA;
struct ASEG;

struct CONSTR;

struct DIFFICULTY;
struct AMB;

extern SW g_sw;
extern DIFFICULTY g_difficulty;
extern QW g_2a2da0;
extern QW g_2a2dd0;

extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
struct LO;
void InvalidateXfSegment(LO *plo, XF *pxf);
void ResetXfTimeRange(void *palo, XF *pxf);
float GRandInRange(float, float);
void SetSlotSoSmp(SLOTSO *, float);
struct LO;
s128 PosLoWorld(LO *plo);
void FindCrvClosestPointAll(CRV *pcrv, QW pos, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
f32 bevy_player_p5_target_1e77e8(CRV *);
f32 SMaxCrv(struct CRV *crv);
LO *PpoNearestPlayableSw(SW *, QW);
AMB *NewEmitter(int);
void SetAmbPos(AMB *, QW);
QW ConvertAloPos(LO *, LO *, QW);
void OnDifficultyBreak(DIFFICULTY *pdiff, QW pos, int cprize, int dPrize, SO *pso);
struct ASEGA;
void ApplyAsegToHandle(ASEG *, SO *, float, float, int, ASEGA **);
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
    case SLOTSOS_Nil:
    case SLOTSOS_Idle:
    case SLOTSOS_TurnBack:
    case SLOTSOS_Alert:
        SetXfKind(pso, pso->pxfAngular, pso->kindAngular);
        InvalidateXfSegment(pso, pso->pxfAngular);
        break;
    }
    switch (state) {
    case SLOTSOS_Idle: {
        pso->Slot35(g_2a2dd0);
        ResetXfTimeRange(pso, pso->pxfAngular);
        float now = g_2dded0.t;
        pso->tNext = now + GRandInRange(pso->field_0x158, pso->field_0x15C);
        break;
    }
    case SLOTSOS_Wander: {
        pso->SetGrfField(4);
        float now = g_2dded0.t;
        pso->tNext = now + GRandInRange(pso->field_0x160, pso->field_0x164);
        break;
    }
    case SLOTSOS_TurnBack: {
        float radHeading;
        float reverse = -1.0f;
        pso->duWander *= reverse;
        QW forward = pso->PmatWorld()->row[0];
        ConvertOffsetToSpherical(VectorScaleX(forward, VectorHolderFromFloat(reverse).m_q), &radHeading, 0, 0);
        SetSlotSoHeading(pso, radHeading);
        pso->Slot35(g_2a2dd0);
        SetXfKind(pso, pso->pxfAngular, 1);
        InvalidateXfSegment(pso, pso->pxfAngular);
        break;
    }
    case SLOTSOS_Alert:
        pso->Slot35(g_2a2dd0);
        SetSlotSoSmp(pso, pso->smpScale * 2.0f);
        SetXfKind(pso, pso->pxfAngular, 1);
        InvalidateXfSegment(pso, pso->pxfAngular);
        break;
    case SLOTSOS_Flee: {
        VECTORQUAD posFrom, posTo, offset, velocity;
        posFrom.q = PosLoWorld(pso);
        if (pso->pcrvFlee) {
            float sClosest;
            FindCrvClosestPointAll(pso->pcrvFlee, posFrom.q, 0, &posTo.q, 0, &pso->uWander, &sClosest);
            pso->duWander = bevy_player_p5_target_1e77e8(pso->pcrvFlee);
            float dtApproach = LaneX(SqrtX(SquaredLength(VectorSub(posFrom.q, posTo.q)))) / pso->field_0x1D0;
            pso->tFade = g_2dded0.t + dtApproach + (SMaxCrv(pso->pcrvFlee) - sClosest) / pso->field_0x1D0 - pso->dtFade;
        } else {
            LO *ploNearest = PpoNearestPlayableSw(&g_sw, posFrom.q);
            posTo.q = posFrom.q;
            posFrom.q = PosLoWorld(ploNearest);
            pso->tFade = g_2dded0.t + 2.0f;
        }
        offset.q = VectorSub(posTo.q, posFrom.q);
        offset.v.z = 0.0f;
        QW direction;
        QW fallback = g_2a2da0;
        NormalizeOrFallback(&direction, offset.q, fallback);
        velocity.q = VectorScaleX(direction, VectorHolderFromMemory(pso->field_0x1D0).m_q);
        pso->Slot35(velocity.q);
        pso->SetGrfField(4);
        break;
    }
    case SLOTSOS_Break: {
        AMB *pamb = NewEmitter(0x14);
        SetEmitterUnpositioned(pamb, 0);
        SetAmbPos(pamb, PosLoWorld(pso));
        OnDifficultyBreak(&g_difficulty, ConvertAloPos(pso, 0, pso->posPrize), pso->field_0x230, -100, pso);
        pso->Remove();
        break;
    }
    }
    pso->state = state;
    pso->tState = g_2dded0.t;
    if (state != SLOTSOS_TurnBack)
        ApplyAsegToHandle(pso->aslot[state].paseg, pso, 0.0f, 1.0f, pso->aslot[state].def | 1, &pso->pactAnim);
}
