/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "sly2.h"
#include "vu0inline.h"
#include "pzo_hide.h"

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
float GRandInRange(float low, float high);
QW ComputePolarOffset(float angle, float sRadius, float z);
extern QW g_2a2dc0;
extern float g_2be8c4;
}

extern "C" void AttachCyl_GetRandomPos(ATTACHCYL *attach, QW *outPos, QW *outCopy)
{
    float angle = GRandInRange(-3.14159265f, 3.14159265f);
    float sRadius = GRandInRange(0.0f, g_2be8c4) + attach->heightOffset;
    QW base = PosLoWorld((LO *)attach);
    QW cylinder = ComputePolarOffset(angle, sRadius, 0.0f);
    *outPos = VectorAdd(base, cylinder);
    *outCopy = g_2a2dc0;
}
