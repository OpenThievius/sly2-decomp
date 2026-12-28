#include "geom.h"
#include "so.h"
extern "C" void ShowSoGeom(SO *, GEOM *);

extern "C" void EnableAloPart(SO *pso, int alo)
{
    for (int igeom = 0; igeom < pso->cgeom; igeom++) {
        GEOM *pgeom = &pso->ageom[igeom];
        if (pgeom->alo == alo)
            ShowSoGeom(pso, pgeom);
    }
}
