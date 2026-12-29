// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "carrypart.h"
extern "C" {
struct CRV;
void EvaluateCrvFromU(CRV *pcrv, float u, QW *ppos, QW *pnormTangent);
void FindClosestPointOnSegment(QW pos, QW lineStart, QW lineEnd, QW *closestOut, float *parameterOut, float *distanceOut);
}

/* The point nearest pos of the segment between the two animations' start curves at u */
extern "C" void Carry_ClosestPointOnStartCurves(CARRYPART *pcarry, float u, QW pos, float *pu, float *ps)
{
    QW posA;
    QW posB;
    EvaluateCrvFromU(pcarry->ablend[0].pcrvStart, u, &posA, 0);
    EvaluateCrvFromU(pcarry->ablend[1].pcrvStart, u, &posB, 0);
    FindClosestPointOnSegment(pos, posA, posB, 0, pu, ps);
}
