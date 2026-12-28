// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "so.h"
#include "geom.h"
#include "xp.h"
extern "C" void AddSafePointOnGeom(void *plist, GEOM *pgeom, QW pos);
struct ATTACH;
extern "C" void AddAttachSafePoint(ATTACH *pattach);
struct JTPIPE;
extern "C" void UpdateJtPipeLook(JTPIPE *pjtpipe);

extern "C" void UpdateMurrayStandOn(MURRAY *pmurray)
{
    switch (pmurray->state) {
    case MURRAYS_Stand: case MURRAYS_Run: case MURRAYS_Lift: case MURRAYS_Carry: case MURRAYS_ThrowAim: case MURRAYS_Throw: case 9: case 10: case 18: case 21: {
        XP *pxp = (XP *)pmurray->psoSurface;
        if (pxp && pxp->vecNormal.z > 0.7f && !(pxp->axpd[1].pso->grfso & 0x20000000UL) && pmurray->field_0x108C == 0)
            AddSafePointOnGeom(pmurray->PvPart9E0(), pxp->axpd[1].pgeom, pxp->axpd[1].posConv);
        break;
    }
    case MURRAYS_Attach:
        AddAttachSafePoint((ATTACH *)pmurray->PvAttach());
        break;
    case MURRAYS_Pipe:
        UpdateJtPipeLook((JTPIPE *)pmurray->PvPipe());
        break;
    }
}
