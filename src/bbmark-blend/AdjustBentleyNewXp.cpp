// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "geom.h"
#include "xp.h"
#include "bentley.h"
extern "C" void AdjustJtZapNewXp(void *, XP *);
extern "C" void func_0019E9C8(void *, XP *);
extern "C" void AdjustStepNewXp(BENTLEY *, XP *, int);
extern "C" void AdjustBentleyNewXp(BENTLEY *pbentley, XP *pxp, int ixpd)
{
    if ((pxp->axpd[ixpd].pgeom->grf & (1UL << 48)) == 0) {
        switch (pbentley->state) {
        case 4:
            AdjustJtZapNewXp(pbentley->PvZap(), pxp);
            break;
        case 0xD:
            func_0019E9C8(pbentley->PvPipe(), pxp);
            break;
        default:
            AdjustStepNewXp(pbentley, pxp, ixpd);
            break;
        }
    }
}
