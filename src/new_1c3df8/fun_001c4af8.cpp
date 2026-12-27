// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "vu0inline.h"
extern "C" QW PosLoWorld(LO *);
extern const float RO_002A7708;
LO *func_001C4AF8(SW *psw, QW pos)
{
    LO *ploNearest = 0;
    float sNearest = RO_002A7708;
    for (int ilo = 0; ilo < psw->clo; ilo++) {
        LO *plo = psw->aplo[ilo];
        if ((plo->grfo >> 60 & 1) == 0)
            continue;
        float distance = LaneXMoved(SquaredLength(VectorSub(pos, PosLoWorld(plo))));
        if (distance < sNearest) {
            sNearest = distance;
            ploNearest = plo;
        }
    }
    return ploNearest;
}
