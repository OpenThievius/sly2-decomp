#include "geom.h"
#include "so.h"
extern "C" GEOM *PpartFindAlo(SO *pso, int alo)
{
    for (int igeom = 0; igeom < pso->cgeom; igeom++) {
        if (pso->ageom[igeom].alo == alo)
            return &pso->ageom[igeom];
    }
    return 0;
}
