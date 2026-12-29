// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "vu0inline.h"
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern const float RO_002A7708;
extern "C" LO *PpoNearestPlayableSw(SW *psw, QW pos)
{
    LO *ploNearest = 0;
    float sSqNearest = RO_002A7708;
    for (int ilo = 0; ilo < psw->clo; ilo++) {
        LO *plo = psw->aplo[ilo];
        if ((plo->grfo >> 60 & 1) == 0)
            continue;
        float sSq = LaneXMoved(SquaredLength(VectorSub(pos, PosLoWorld(plo))));
        if (sSq < sSqNearest) {
            sSqNearest = sSq;
            ploNearest = plo;
        }
    }
    return ploNearest;
}
