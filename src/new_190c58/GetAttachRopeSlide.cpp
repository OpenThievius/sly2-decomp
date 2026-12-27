// SPDX-License-Identifier: GPL-3.0-or-later
#include "attach.h"
#include "clock.h"
#include "crv.h"
#include "joy.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "smp.h"
#include "vectorops.h"
#include "vectorquad.h"

extern "C" {
extern CLOCK g_2dded0;
extern QW g_2a2dc0;
extern QW g_2a2dd0;
extern const f32 D_FLT_002BF668;
void EvaluateCrvFromU(CRV *pcrv, f32 u, QW *ppos, QW *ptangent);
f32 SFromCrvU(CRV *pcrv, f32 u);
f32 SMaxCrv(struct CRV *crv);
f32 GSmooth__FfffP3SMPPf(f32 value, f32 goal, f32 dt, SMP *psmp, f32 *pdvalue);
QW ComputePolarOffset(f32 rad, f32 radius, f32 z);

static inline f32 Limit(f32 value, f32 lower, f32 upper)
{
    if (value < lower)
        return lower;
    if (upper < value)
        return upper;
    return value;
}

void GetAttachRopeSlide(ATTACH *pattach, CRV *pcrv, QW *ppos, QW *pvelocity, f32 u)
{
    JOY *pjoy = pattach->pjt->pjoy;
    VECTORQUAD pos, tangent;
    EvaluateCrvFromU(pcrv, u, &pos.q, &tangent.q);
    tangent.q = UnitVectorOr(VectorSub(tangent.q, VectorScaleX(g_2a2dc0, DotProduct(tangent.q, g_2a2dc0))), g_2a2dd0);
    VECTORQUAD stick;
    stick.q = ComputePolarOffset(pattach->pjt->pjoy->radStick, pattach->field_0x2A0 * pjoy->uStick, 0.0f);
    f32 speed = LaneX(DotProduct(stick.q, tangent.q));
    f32 s = SFromCrvU(pcrv, u);
    SMP smp;
    smp.svSlow = pattach->field_0x260;
    smp.svFast = pattach->field_0x2A0;
    smp.dtFast = D_FLT_002BF668;
    f32 speedMin, speedMax;
    GSmooth__FfffP3SMPPf(s, 50.0f, g_2dded0.dt, &smp, &speedMin);
    GSmooth__FfffP3SMPPf(s, SMaxCrv(pcrv) - 50.0f, g_2dded0.dt, &smp, &speedMax);
    *ppos = VectorSub(pos.q, pattach->pjt->posLocal);
    *pvelocity = VectorScaleX(tangent.q, VectorHolderFromFloat(Limit(speed, speedMin, speedMax)).m_q);
}
}
