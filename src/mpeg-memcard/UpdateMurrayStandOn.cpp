// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "so.h"
#include "geom.h"
#include "xp.h"
extern "C" void AddSafePointOnGeom(void *, GEOM *, QW);
extern "C" void func_001942F0(void *);
extern "C" void UpdateJtPipeLook(void *);

extern "C" void UpdateMurrayStandOn(MURRAY *pmurray)
{
    switch (pmurray->state) {
    case 0: case 1: case 4: case 5: case 7: case 8: case 9: case 10: case 18: case 21: {
        XP *pxp = (XP *)pmurray->psoSurface;
        if (pxp && pxp->vecNormal.z > 0.7f && !(pxp->axpd[1].pso->grfso & 0x20000000UL) && pmurray->field_0x108C == 0)
            AddSafePointOnGeom(pmurray->PvPart9E0(), pxp->axpd[1].pgeom, pxp->axpd[1].posConv);
        break;
    }
    case 13:
        func_001942F0(pmurray->PvAttach());
        break;
    case 20:
        UpdateJtPipeLook(pmurray->PvPipe());
        break;
    }
}
