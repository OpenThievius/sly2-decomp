// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "sohit.h"
#include "phys.h"
#include "wkr.h"
#include "clq.h"
#include "util_splice_bif_api.h"

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
struct CONSTR;
QW ApplyConstrLocal(CONSTR *pconstr, XF *pxf, QW v);
extern QW g_2a2da0;
extern QW g_2a2dc0;
}

static inline VectorHolder NormalizeOrFallback(QW vector, QW fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneX(length) < 0.0001f)
        length = fallback;
    else
        length = ScaleByReciprocalX(vector, length);
    VectorHolder unit;
    unit.m_q = length;
    return unit;
}

static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

static inline float GLimit(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

extern "C" int SoHit_FTakeHit(SOHIT *psohit, WKR *pwkr)
{
    if (!(pwkr->flags & 8))
        return 0;
    psohit->hp += pwkr->damage;
    if (psohit->hp <= 0) {
        psohit->Slot82(0);
    } else if (psohit->pphys != 0 && psohit->pphys->ctForce != 3) {
        QW offset = VectorSub(PosLoWorld(psohit), pwkr->pos);
        QW flat = VectorSub(offset, VectorScaleX(g_2a2dc0, DotProduct(offset, g_2a2dc0)));
        QW direction = NormalizeOrFallback(flat, g_2a2da0).m_q;
        float speed = GLimit(GEvaluateClq((CLQ *)&psohit->vecKnock, (float)-pwkr->damage), psohit->lmKnock.gMin, psohit->lmKnock.gMax);
        QW velocity = psohit->GetVelocityVec();
        velocity = ScaleAddX(velocity, direction, VectorHolderFromFloat(speed).m_q);
        velocity = ClampVectorLength(velocity, psohit->lmKnock.gMax);
        velocity = ApplyConstrLocal((CONSTR *)&psohit->pphys->cnstrForce, psohit->pxfLinear, velocity);
        psohit->Slot35(velocity);
    }
    return 1;
}
