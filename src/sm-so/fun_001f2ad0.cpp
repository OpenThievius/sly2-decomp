// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
#include "geom.h"
extern "C" {
void func_001F2AD0(SO *pso, GEOM *pgeom) {
    if (!(pgeom->grf & GEOM_HIDDEN)) {
        pgeom->grf |= GEOM_HIDDEN;
        if ((int)(pso->grfo >> 0x3C) & 1) {
            RemoveSoGeomFromOxa(pso, pgeom);
        }
    }
}
}
