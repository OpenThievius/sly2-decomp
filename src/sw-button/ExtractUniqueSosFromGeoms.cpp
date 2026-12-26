#include "sly2.h"
#include "so.h"
#include "alloc.h"
#include "geom.h"
extern "C" void *AllocateBackMemory(ALLOCREQ *);
void ExtractUniqueSosFromGeoms(int cgeom, GEOM **ageom, int *pcso, SO ***papso)
{
    int cso = 0;
    ALLOCREQ req;
    req.cb = cgeom << 2;
    req.cbAlign = 0x10;
    SO **apso = (SO **)AllocateBackMemory(&req);
    for (int igeom = 0; igeom < cgeom; igeom++) {
        SO *pso = ageom[igeom]->pso;
        if ((pso->grfso & 0x40000000UL) == 0) {
            pso->grfso |= 0x40000000UL;
            apso[cso++] = pso;
        }
    }
    for (int iso = 0; iso < cso; iso++)
        apso[iso]->grfso = apso[iso]->grfso & ~0x40000000UL;
    *pcso = cso;
    *papso = apso;
}
