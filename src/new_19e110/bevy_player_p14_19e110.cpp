#include "types.h"
#include "crv.h"
#include "jtpipe.h"
#include "lm.h"
extern "C" {
f32 SMinCrv(struct CRV *crv);
f32 SMaxCrv(struct CRV *crv);
}
/* The arc lengths the player may ride between: any on a closed pipe, else short of both ends, farther from the end behind it */
extern "C" void bevy_player_p14_19e110(JTPIPE *ppipe, LM *plm)
{
    PIPE *ppath = ppipe->ppath;
    if (ppath->closed != 0) {
        plm->gMin = -3.402823466e+38f;
        plm->gMax = 3.402823466e+38f;
        return;
    }
    if (ppipe->fReverse != 0) {
        plm->gMin = SMinCrv(ppath) + 35.0f;
        plm->gMax = SMaxCrv(ppipe->ppath) - 100.0f;
    } else {
        plm->gMin = SMinCrv(ppath) + 100.0f;
        plm->gMax = SMaxCrv(ppipe->ppath) - 35.0f;
    }
}
