// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "types.h"
#include "pzo_hide.h"

extern "C" void PostLoLoad(LO *plo);
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
QW ConvertAloPos(LO *from, LO *to, QW position);
extern float D_FLT_002BE904;
}

extern "C" void AttachZone_PostLoad(ATTACHZONE *pzone)
{
    PostLoLoad((LO *)pzone);
    if (pzone->radius == 1e10f) {
        QW posObject = PosLoWorld((LO *)pzone);
        QW posPoint = ConvertAloPos((LO *)pzone, 0, pzone->field_0x110);
        QW toObject = VectorSub(posObject, posPoint);
        float length = LaneX(SqrtX(SquaredLength(toObject)));
        pzone->radius = length + D_FLT_002BE904;
    }
}
