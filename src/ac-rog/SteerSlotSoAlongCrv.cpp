/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "slotso.h"
#include "crv.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "goals.h"

struct CONSTR;

struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void FindCrvClosestPointFromU(struct CRV *pcrv, QW pos, float u, struct CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
extern "C" f32 UMinCrv(struct CRV *crv);
extern "C" f32 UMaxCrv(struct CRV *crv);
extern "C" void EvaluateCrvFromU(CRV *pcrv, float u, QW *ppos, QW *pnormTangent);
extern "C" void SetSlotSoState(SLOTSO *, int);
extern "C" QW g_2a2da0;

/* `v` divided by its length, or `fallback` when the length is too small to divide by */
static inline QW DivideByLengthOr(QW v, QW magnitude, QW fallback)
{
    if (LaneXMoved(magnitude) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(v, magnitude);
}

/* A vector of the given length along `v`, or along `fallback` when `v` is too short to have a direction */
static inline QW VectorOfLength(QW v, QW fallback, float length)
{
    VECTORQW copy;
    copy.q = VectorCopy(v);
    QW magnitude = SqrtX(SquaredLength(copy.q));
    QW direction = DivideByLengthOr(v, magnitude, fallback);
    VECTORQW scaled;
    scaled.q = VectorScaleX(direction, VectorHolderFromFloat(length).m_q);
    return scaled.q;
}

extern "C" void SteerSlotSoAlongCrv(SLOTSO *pso)
{
    CRV *pcrv;
    float speed;

    switch (pso->state) {
    case SLOTSOS_Wander:
        pcrv = pso->pcrvWander;
        speed = pso->field_0x1CC;
        break;
    case SLOTSOS_Flee:
        pcrv = pso->pcrvFlee;
        speed = pso->field_0x1D0;
        break;
    default:
        pcrv = 0;
        break;
    }
    if (pcrv != 0) {
        VECTORQW pos;
        pos.q = PosLoWorld(pso);
        FindCrvClosestPointFromU(pcrv, pos.q, pso->uWander, 0, 0, 0, &pso->uWander, 0);
        float u = UWrapCrv(pcrv, pso->uWander + pso->duWander);
        if (u < UMinCrv(pcrv) || UMaxCrv(pcrv) < u) {
            if (pso->state == SLOTSOS_Wander) {
                SetSlotSoState(pso, SLOTSOS_TurnBack);
            }
        } else {
            VECTORQW ahead;
            EvaluateCrvFromU(pcrv, u, &ahead.q, 0);
            QW velocity = VectorOfLength(VectorSub(ahead.q, pos.q), g_2a2da0, speed);
            pso->Slot35(velocity);
        }
    }
}
