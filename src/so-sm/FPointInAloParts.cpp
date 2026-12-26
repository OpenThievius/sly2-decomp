// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "so.h"
#include "geom.h"

extern "C" int PcgtPointInCbspQuick__FP4CBSPP6VECTOR(void *, int, QW);

int FPointInAloParts(SO *pso, QW pos)
{
    for (int ipart = 0; ipart < pso->cgeom; ipart++) {
        GEOM *ppart = &pso->ageom[ipart];
        unsigned long grf = ppart->grf;
        if ((grf & 0x4000000000000UL) != 0) continue;
        if ((grf & 0x2000000000000UL) != 0) {
            float radius = ppart->radius;
            float distanceSquared = LaneX(SquaredLength(VectorSub(pos, ppart->pxf->matWorld.row[3])));
            int inside = distanceSquared < radius * radius;
            if (inside) return 1;
        }
        if (ppart->bsp.absp != 0) {
            if (PcgtPointInCbspQuick__FP4CBSPP6VECTOR(ppart->bsp.absp, 0x7FFFFFFF, pos) != 0) return 1;
        }
    }
    return 0;
}
