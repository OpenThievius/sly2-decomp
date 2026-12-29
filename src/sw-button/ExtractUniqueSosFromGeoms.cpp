// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "alloc.h"
#include "geom.h"

#define SO_GRF_LISTED 0x40000000UL /* SO::grfso: set while the object is already in the list being built */

extern "C" void *AllocateBackMemory(ALLOCREQ *);
extern "C" void ExtractUniqueSosFromGeoms(int cgeom, GEOM **ageom, int *pcso, SO ***papso)
{
    int cso = 0;
    ALLOCREQ req;
    req.cb = cgeom * sizeof(SO *);
    req.cbAlign = 0x10;
    SO **apso = (SO **)AllocateBackMemory(&req);
    for (int igeom = 0; igeom < cgeom; igeom++) {
        SO *pso = ageom[igeom]->pso;
        if ((pso->grfso & SO_GRF_LISTED) == 0) {
            pso->grfso |= SO_GRF_LISTED;
            apso[cso++] = pso;
        }
    }
    for (int iso = 0; iso < cso; iso++)
        apso[iso]->grfso &= ~SO_GRF_LISTED;
    *pcso = cso;
    *papso = apso;
}
