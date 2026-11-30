// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "types.h"

extern "C" {
void PostLoLoad(void *plo);
QW PosLoWorld(void *plo);
QW ConvertAloPos(void *plo, int index, QW point);
extern float D_FLT_002BE904;
}

struct ALO {
    u8 unknown_0x0[0x38];
    float radius;
    u8 unknown_0x3C[0xD4];
    QW point;
};

void func_001843F0(ALO *palo)
{
    PostLoLoad(palo);
    if (palo->radius == 1e10f) {
        QW posObject = PosLoWorld(palo);
        QW posPoint = ConvertAloPos(palo, 0, palo->point);
        QW distance = VectorSub(posObject, posPoint);
        float length = LaneX(SqrtX(SquaredLength(distance)));
        palo->radius = length + D_FLT_002BE904;
    }
}
