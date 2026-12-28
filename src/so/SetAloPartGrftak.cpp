// SPDX-License-Identifier: GPL-3.0-or-later
#include "geom.h"
#include "so.h"
extern "C" {
void SetAloPartGrftak(SO *pso, s32 alo, s32 grftak) {
    for (s32 igeom = 0; igeom < pso->cgeom; igeom++) {
        GEOM *pgeom = &pso->ageom[igeom];
        if (pgeom->alo == alo) {
            pgeom->grftak = grftak;
        }
    }
}
}
