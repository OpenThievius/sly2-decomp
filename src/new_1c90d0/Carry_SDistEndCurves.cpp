// SPDX-License-Identifier: GPL-3.0-or-later
#include "carrypart.h"
extern "C" void Carry_ClosestPointOnEndCurves(CARRYPART *pcarry, float u, QW pos, float *pu, float *ps);
extern "C" float Carry_SDistEndCurves(CARRYPROBE *pprobe, float u)
{
    float dist;
    Carry_ClosestPointOnEndCurves(pprobe->pcarry, u, pprobe->posFlat, 0, &dist);
    return dist;
}
