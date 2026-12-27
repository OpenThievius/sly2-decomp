// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "geom.h"
#include "oxa.h"
extern "C" {
s32 FFilterOxaBasic(OXA *poxaIgnore, GEOM *pgeom) {
    s32 fAccept = 0;
    if (!(pgeom->grf & (1ULL << 48))) {
        OXA *poxa = pgeom->pso->poxa;
        if (!(poxa->grf & OXA_GRF_NOXPS)) {
            fAccept = poxa != poxaIgnore;
        }
    }
    return fAccept;
}
}
