#include "types.h"
#include "attach.h"
#include "tn.h"
#include "geom.h"
extern "C" {
extern int D_002BF670;
/* Makes the attachment's tunnel one with a single camera step (D_002BF670), no curve and no collision tree. */
void ResetJtDynamicTunnel__FP2JT(ATTACH *pattach) {
    TN *ptn = pattach->ptn;
    ((GEOMBSP *)ptn->bspc)->field_0x4 = 0;
    ptn->flags = FTND_FORWARD | FTND_FREE;
    ((GEOMBSP *)ptn->bspc)->cbsp = 0;
    ptn->pcbsp = 0;
    ptn->pcrv = 0;
    ptn->pstep = &D_002BF670;
    ptn->cstep = 1;
    ptn->fCylinder = 0;
    ptn->fPullBack = 1;
    ptn->pri = 3;
    ptn->fAir = 0;
    ptn->fPushIn = 0;
    ptn->dpanMax = 0;
    ptn->sClosest = 0;
}
}
