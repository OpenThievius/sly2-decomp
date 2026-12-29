// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "pzo_hide.h"

extern "C" float GRandInRange(float, float);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" QW ComputeDirectionFromAngles(float, float, float);
extern float g_2be8b0;
extern QW g_2a2dc0;

extern "C" void Member_GetRandomPos(MEMBER *pmember, QW *ppos, QW *pnormal)
{
    void *plo = pmember->Slot6();
    float azimuth = GRandInRange(-3.1415927f, 3.1415927f);
    float u = GRandInRange(-1.0f, 1.0f);
    float elevation = __builtin_fabsf(u) * u * 1.5707964f;
    float radius = GRandInRange(0.0f, g_2be8b0);
    QW center = PosLoWorld((LO *)plo);
    QW offset = ComputeDirectionFromAngles(azimuth, elevation, radius);
    *ppos = VectorAdd(center, offset);
    *pnormal = g_2a2dc0;
}
