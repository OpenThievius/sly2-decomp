// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "vu0inline.h"
extern "C" QW PosLoWorld(LO *);
extern const float RO_002A7708;
LO *func_001C4AF8(SW *psw, QW pos)
{
    LO *ploNearest = 0;
    float best = RO_002A7708;
    for (int index = 0; index < psw->clo; index++) {
        LO *plo = psw->aplo[index];
        if ((plo->grfo >> 60 & 1) == 0)
            continue;
        float distance = LaneXMoved(SquaredLength(VectorSub(pos, PosLoWorld(plo))));
        if (distance < best) {
            best = distance;
            ploNearest = plo;
        }
    }
    return ploNearest;
}
