// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cg.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorops.h"

extern "C" {
void FindClosestPointOnSegment(QW, QW, QW, void *, float *, float *);
extern QW g_2a2dc0;

/* The point of a path-graph face closest to pos: on the first edge pos lies outside of (seen from above), or the point of the face's plane straight
   above or below pos. */
QW PosClosestOnCgt(CGF *pcgf, QW pos)
{
    VECTOR posClosest;
    QW pos0 = pcgf->apcgv[0]->pos;
    VectorHolder posOrigin = HolderOf(pos0);
    QW pos1 = pcgf->apcgv[1]->pos;
    QW pos2 = pcgf->apcgv[2]->pos;
    VectorHolder posLast = HolderOf(pos2);
    if (LaneZInGeneralRegister(CrossProduct(VectorSub(pos, pos0), VectorSub(pos1, pos0))) > 0.0f) {
        FindClosestPointOnSegment(pos, pos0, pos1, &posClosest, 0, 0);
    } else if (LaneZInGeneralRegister(CrossProduct(VectorSub(pos, pos1), VectorSub(pos2, pos1))) > 0.0f) {
        FindClosestPointOnSegment(pos, pos1, pos2, &posClosest, 0, 0);
    } else if (LaneZInGeneralRegister(CrossProduct(VectorSub(pos, pos2), VectorSub(pos0, pos2))) > 0.0f) {
        FindClosestPointOnSegment(pos, pos2, pos0, &posClosest, 0, 0);
    } else {
        QW normal = CrossProduct(VectorSub(pos1, pos0), VectorSub(posLast.m_q, posOrigin.m_q));
        float distance = LaneXMoved(DotProduct(VectorSub(posOrigin.m_q, pos), normal));
        *(QW *)&posClosest = ScaleAddX(pos, g_2a2dc0, VectorHolderFromFloat(distance / LaneZInGeneralRegister(normal)).m_q);
    }
    return *(QW *)&posClosest;
}
}
