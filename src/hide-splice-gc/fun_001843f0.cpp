// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "types.h"
#include "pzo_hide.h"

extern "C" {
void PostLoLoad(void *plo);
QW PosLoWorld(void *plo);
QW ConvertAloPos(void *plo, int index, QW point);
extern float D_FLT_002BE904;
}


void func_001843F0(ATTACHZONE *pzone)
{
    PostLoLoad(pzone);
    if (pzone->radius == 1e10f) {
        QW posObject = PosLoWorld(pzone);
        QW posPoint = ConvertAloPos(pzone, 0, pzone->field_0x110);
        QW distance = VectorSub(posObject, posPoint);
        float length = LaneX(SqrtX(SquaredLength(distance)));
        pzone->radius = length + D_FLT_002BE904;
    }
}
