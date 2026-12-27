#include "geom.h"
#include "so.h"
extern "C" void func_001F2AD0(SO *, GEOM *);

extern "C" void func_001F6B48(SO *pso, int alo)
{
    for (int igeom = 0; igeom < pso->cgeom; igeom++) {
        GEOM *pgeom = &pso->ageom[igeom];
        if (pgeom->alo == alo)
            func_001F2AD0(pso, pgeom);
    }
}
