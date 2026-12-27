#include "geom.h"
#include "so.h"
extern "C" {
void func_001F68A8(SO *pso, int value)
{
    for (int igeom = 0; igeom < pso->cgeom; igeom++) {
        /* &pso->ageom[igeom], summed index first */
        GEOM *pgeom = (GEOM *)(igeom * sizeof(GEOM) + (uptr)pso->ageom);
        pgeom->loadBits.fBit48 = value;
    }
}
}
