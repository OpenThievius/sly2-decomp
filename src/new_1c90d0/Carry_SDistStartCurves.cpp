// SPDX-License-Identifier: GPL-3.0-or-later
#include "carrypart.h"

extern "C" void Carry_ClosestPointOnStartCurves(CARRYPART *pcarry, float u, QW pos, float *pu, float *ps);

extern "C" float Carry_SDistStartCurves(CARRYPROBE *pprobe, float u)
{
    float dist;
    Carry_ClosestPointOnStartCurves(pprobe->pcarry, u, pprobe->posFlat, 0, &dist);
    return dist;
}
