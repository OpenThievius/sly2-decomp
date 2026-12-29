// SPDX-License-Identifier: GPL-3.0-or-later
#include "geom.h"
#include "so.h"

extern "C" void CacheSoGeomWorlds(SO *pso)
{
    for (int index = 0; index < pso->cgeom; index++) {
        GEOM *pgeom = &pso->ageom[index];
        if (!(pgeom->grf & GEOM_HIDDEN)) {
            XF *pxf = pgeom->pxf;
            pgeom->matWorld = pxf->matWorld;
            pgeom->generationMat = pxf->generation;
        }
    }
}
