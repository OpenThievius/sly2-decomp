#include "so.h"
#include "geom.h"
extern "C" void RemoveSoGeomsFromOxa(SO *pso) {
    for (int index = 0; index < pso->cgeom; index++) {
        GEOM *pgeom = &pso->ageom[index];
        if (!(pgeom->grf & (1UL << 50)))
            RemoveSoGeomFromOxa(pso, pgeom);
    }
}
