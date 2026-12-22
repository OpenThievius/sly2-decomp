// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" void ClosestPointOnLine(QW pos, QW posA, QW posB, QW *pclosest, float *pu, float *pdist)
{
    QW lineDirection = VectorSub(posB, posA);
    QW copy = VectorCopy(lineDirection);
    QW offset = VectorSub(pos, posA);
    float numerator = LaneXInGeneralRegister(DotProduct(offset, copy));
    float denominator = LaneXInGeneralRegister(SquaredLength(copy));
    float u = numerator / denominator;
    if (pu != 0) {
        *pu = u;
    }
    if (pclosest != 0 || pdist != 0) {
        QW closest = ScaleAddX(posA, lineDirection, VectorHolderFromFloat(u).m_q);
        if (pclosest != 0) {
            *pclosest = GeneralFromVector(closest);
        }
        if (pdist != 0) {
            *(int *)pdist = VectorWordX(SqrtX(SquaredLength(VectorSub(pos, closest))));
        }
    }
}
