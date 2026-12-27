#include "geom.h"
#include "so.h"
extern "C" {
void func_001F6978(SO *pso, int oid)
{
    for (int iglob = 0; iglob < pso->globset.cglob; iglob++) {
        GLOBENTRY *pglob = &pso->globset.aglobi[iglob];
        if (pglob->oid == oid) {
            GEOM *pgeom = pglob->pgeom;
            pglob->grf &= ~GLOBENTRY_HIDDEN;
            if (pgeom) pgeom->grf &= ~GEOM_HIDDEN;
        }
    }
}
}
