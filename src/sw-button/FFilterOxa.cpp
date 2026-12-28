// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
#include "oxa.h"
#include "geom.h"
extern "C" int IMax(int, int);
extern "C" int FFilterOxa(OXA *poxaIgnore, GEOM *pgeom)
{
    OXA *poxa = pgeom->pso->poxa;
    if (pgeom->grf & (1ULL << 48)) return 0;
    if (poxa->grf & OXA_GRF_NOXPS) return 0;
    if (poxa == poxaIgnore) return 0;
    int ignoreByOwner = poxaIgnore->owner->FIgnoreIntersection(poxa->owner);
    int ignoreByOther = poxa->owner->FIgnoreIntersection(poxaIgnore->owner);
    int ignore = IMax(ignoreByOwner, ignoreByOther);
    return ignore != 1 && ignore != 3;
}
