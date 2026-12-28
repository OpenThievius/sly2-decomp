// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "geom.h"
#include "xp.h"
#include "bentley.h"
extern "C" void AdjustJtZapNewXp(void *, XP *, int);
extern "C" void AdjustJtPipeNewXp(void *, XP *, int);
struct STEP;
extern "C" void AdjustStepNewXp(STEP *pstep, XP *pxp, int iside);
extern "C" void AdjustBentleyNewXp(BENTLEY *pbentley, XP *pxp, int ixpd)
{
    if ((pxp->axpd[ixpd].pgeom->grf & (1UL << 48)) == 0) {
        switch (pbentley->state) {
        case 4:
            AdjustJtZapNewXp(pbentley->PvZap(), pxp, ixpd);
            break;
        case 0xD:
            AdjustJtPipeNewXp(pbentley->PvPipe(), pxp, ixpd);
            break;
        default:
            AdjustStepNewXp(pbentley, pxp, ixpd);
            break;
        }
    }
}
