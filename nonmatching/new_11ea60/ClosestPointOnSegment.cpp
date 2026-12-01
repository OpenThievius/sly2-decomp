#include "vu0inline.h"
#include "sly2.h"
#include "ps2inline.h"
extern "C" void ClosestPointOnSegment(QW pos, QW posA, QW posB, QW *pclosest, float *pu, float *pdist)
{
    QW edge = VectorSub(posB, posA);
    QW offset = VectorSub(pos, posA);
    QW squares = SquaredLength(edge);
    QW products = DotProduct(offset, edge);
    float numerator = LaneX(products);
    float denominator = LaneX(squares);
    float u = numerator / denominator;
    float zero = 0.0f;
    float one = 1.0f;
    if (u < zero)
        u = zero;
    else if (one < u)
        u = one;
    if (pu != 0)
        *pu = u;
    if (pclosest != 0 || pdist != 0) {
        VectorHolder scale = VectorHolderFromFloat(u);
        QW closest = ScaleAddX(posA, edge, scale.m_q);
        if (pclosest != 0)
            *pclosest = GeneralFromVector(closest);
        if (pdist != 0)
            *(u32 *)pdist = VectorWordX(SqrtX(SquaredLength(VectorSub(pos, closest))));
    }
}
