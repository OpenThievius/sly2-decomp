// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CRV;
extern "C" {
void GetPathPosFromS(CRV *pcrv, QW *ppos, QW *pnormTangent, float s);
float atan2f(float, float);
extern QW g_2a2dc0;
extern QW g_2a2da0;
}

/* v scaled to unit length, or fallback when it is too short */
static inline QW NormalizeOr(QW v, QW fallback)
{
    QW length = SqrtX(DotProduct(v, v));
    if (LaneX(length) < 0.0001f)
        length = fallback;
    else
        length = ScaleByReciprocalX(v, length);
    return length;
}

/* where the player stands beside the curve at the distance s along it (his reach away, sideways), and the heading that faces it; either result may be
   left out */
extern "C" void AttachCrv_GetPosFromParam(CRV *pcrv, JT *pjt, QW *ppos, float *pradHeading, float s)
{
    VECTOR pos;
    VECTOR tangent;
    GetPathPosFromS(pcrv, (QW *)&pos, (QW *)&tangent, s);
    QW side = NormalizeOr(CrossProduct(*(QW *)&tangent, g_2a2dc0), g_2a2da0);
    if (ppos)
        *ppos = VectorSub(ScaleAddX(*(QW *)&pos, side, VectorHolderFromMemory(pjt->field_0x103C).m_q), pjt->posLocal); // retail: lw rX,off(rY); qmtc2.ni rX
    if (pradHeading) {
        if (pjt->field_0x1040 == 1)
            side = VectorScaleX(side, VectorHolderFromFloat(-1.0f).m_q);
        float x = LaneX(side);
        *pradHeading = atan2f(LaneYInGeneralRegister(side), x);
    }
}
