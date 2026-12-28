// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
#include "geom.h"
extern "C" {
void HideAloGlobs(SO *pso) {
    for (s32 iglob = 0; iglob < pso->globset.cglob; iglob++) {
        GLOBENTRY *pglob = &pso->globset.aglobi[iglob];
        GEOM *pgeom = pglob->pgeom;
        pglob->grf |= GLOBENTRY_HIDDEN;
        if (pgeom != 0) pgeom->grf |= GEOM_HIDDEN;
    }
}
}
