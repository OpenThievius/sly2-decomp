// SPDX-License-Identifier: GPL-3.0-or-later
#include "carrypart.h"
extern "C" void func_001CC1F8(CARRYPART *pcarry, float u, QW pos, float *pu, float *ps);
extern "C" float Carry_SDistEndCurves(CARRYPROBE *pprobe, float u)
{
    float dist;
    func_001CC1F8(pprobe->pcarry, u, pprobe->posFlat, 0, &dist);
    return dist;
}
