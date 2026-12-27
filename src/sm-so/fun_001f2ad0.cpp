// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
#include "geom.h"
extern "C" {
void func_001F2AD0(SO *pso, GEOM *pgeom) {
    if (!(pgeom->grf & (1UL << 50))) {
        pgeom->grf |= 1UL << 50;
        if ((int)(pso->grfo >> 0x3C) & 1) {
            RemoveSoGeomFromOxa(pso, pgeom);
        }
    }
}
}
