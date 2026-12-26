#include "sly2.h"
#include "carrypart.h"
extern "C" {
void EvaluateCrvFromU(void *, float, QW *, void *);
void FindClosestPointOnSegment(QW, QW, QW, void *, float *, float *);
}

void func_001CC168(CARRYPART *pcarry, float u, QW pos, float *pu, float *ps)
{
    QW posA;
    QW posB;
    EvaluateCrvFromU(pcarry->ablend[0].pcrvStart, u, &posA, 0);
    EvaluateCrvFromU(pcarry->ablend[1].pcrvStart, u, &posB, 0);
    FindClosestPointOnSegment(pos, posA, posB, 0, pu, ps);
}
