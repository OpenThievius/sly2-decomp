// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "carrypart.h"
extern "C" {
void EvaluateCrvFromU(void *, float, QW *, void *);
void FindClosestPointOnSegment(QW, QW, QW, void *, float *, float *);
}

/* The point nearest pos of the segment between the two animations' end curves at u */
void func_001CC1F8(CARRYPART *pcarry, float u, QW pos, float *pu, float *ps)
{
    QW posA;
    QW posB;
    EvaluateCrvFromU(pcarry->ablend[0].pcrvEnd, u, &posA, 0);
    EvaluateCrvFromU(pcarry->ablend[1].pcrvEnd, u, &posB, 0);
    FindClosestPointOnSegment(pos, posA, posB, 0, pu, ps);
}
