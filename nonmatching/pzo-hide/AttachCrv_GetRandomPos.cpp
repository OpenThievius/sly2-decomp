// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
float SRandNearCrv(float, void *, float);
void GetPathPosFromS(float, void *, QW *, QW *);
float GRandInRange(float, float);
extern QW g_2a2dc0;
extern QW g_2a2da0;
extern float g_2be8b8;
extern float g_2be8bc;

void AttachCrv_GetRandomPos(float sNear, void *pcrv, QW *ppos, QW *pnormal)
{
    QW pos;
    QW tangent;
    QW side;
    QW saved;
    float sArc = SRandNearCrv(sNear, pcrv, g_2be8b8);
    GetPathPosFromS(sArc, pcrv, &pos, &tangent);
    QW cross = CrossProduct(tangent, g_2a2dc0);
    QW length = SqrtX(SquaredLength(cross));
    if (LaneX(length) < 0.0001f)
        side = g_2a2da0;
    else
        side = ScaleByReciprocalX(cross, length);
    saved = pos;
    float gRand = GRandInRange(0.0f, g_2be8bc);
    VectorHolder radius = VectorHolderFromFloat(gRand);
    *ppos = ScaleAddX(saved, side, radius.m_q);
    *pnormal = g_2a2dc0;
}
}
