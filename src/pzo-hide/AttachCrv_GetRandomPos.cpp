// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CRV;
extern "C" {
float SRandNearCrv(CRV *pcrv, float s, float ds);
void GetPathPosFromS(CRV *pcrv, VECTOR *ppos, VECTOR *pnormTangent, float s);
float GRandInRange(float gMin, float gMax);
extern QW g_2a2dc0;
extern QW g_2a2da0;
extern float g_2be8b8;
extern float g_2be8bc;

/* v scaled to unit length, or fallback when it is too short */
static inline QW NormalizeOr(QW v, QW fallback)
{
    QW length = SqrtX(DotProduct(v, v));
    if (LaneX(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(v, length);
}

/* a random point beside the curve: near the parameter s, offset sideways by up to g_2be8bc; the normal is always up */
void AttachCrv_GetRandomPos(CRV *pcrv, QW *ppos, QW *pnormal, float s)
{
    VECTOR pos;
    VECTOR tangent;
    float sNear = SRandNearCrv(pcrv, s, g_2be8b8);
    GetPathPosFromS(pcrv, &pos, &tangent, sNear);
    QW side = NormalizeOr(CrossProduct(*(QW *)&tangent, g_2a2dc0), g_2a2da0);
    QW posCurve = *(QW *)&pos;
    VectorHolder radius = VectorHolderFromFloat(GRandInRange(0.0f, g_2be8bc));
    *ppos = ScaleAddX(posCurve, side, radius.m_q);
    *pnormal = g_2a2dc0;
}
}
