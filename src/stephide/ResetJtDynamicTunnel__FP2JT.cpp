#include "types.h"
#include "attach.h"
#include "tn.h"
extern "C" {
extern int D_002BF670;
void ResetJtDynamicTunnel__FP2JT(ATTACH *pattach) {
    TN *ptn = pattach->ptn;
    ((s32 *)ptn->bspc)[1] = 0;
    ptn->flags = 5;
    ((s32 *)ptn->bspc)[0] = 0;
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
