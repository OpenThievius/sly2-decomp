#include "geom.h"
#include "so.h"
extern "C" void HideSoGeom(SO *, GEOM *);

extern "C" void DisableAloPart(SO *pso, int alo)
{
    for (int igeom = 0; igeom < pso->cgeom; igeom++) {
        GEOM *pgeom = &pso->ageom[igeom];
        if (pgeom->alo == alo)
            HideSoGeom(pso, pgeom);
    }
}
