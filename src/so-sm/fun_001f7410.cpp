#include "geom.h"
#include "sly2.h"
#include "so.h"
#include "oxa.h"
#include "xp.h"
#include "wkr.h"
struct SW;
extern "C" {
extern char B_003DD490;
LO *PaloFindWkrAbsorber(LO *, int);
SO *PaloAbsorbWkr(WKR *);
void FreeSwMqList__FP2SWP2MQ(void *, void *);
}
void func_001F7410(SO *pso)
{
    for (XP *pxp = pso->poxa->pcontact; pxp != 0; pxp = pxp->pxpNext) {
        int ixpd = pxp->axpd[0].psoRoot != pso;
        XPD *pxpdSelf = &pxp->axpd[ixpd];
        if (pxpdSelf->pgeom->grftak == 0) continue;
        XPD *pxpdOther = &pxp->axpd[1 - ixpd];
        LO *ploTarget = PaloFindWkrAbsorber(pxpdOther->pso, pxpdSelf->pgeom->grftak);
        if (ploTarget == 0) continue;
        WKR wkr;
        memset(&wkr, 0, sizeof(WKR));
        wkr.psoSource = pso;
        wkr.ppartSource = pxpdSelf->pgeom;
        wkr.ploTarget = ploTarget;
        wkr.grftak = pxpdSelf->pgeom->grftak;
        wkr.damage = pxpdSelf->pgeom->ashGrf[2];
        wkr.pos = pxpdOther->pos;
        wkr.vel = pxpdSelf->vel;
        PaloAbsorbWkr(&wkr);
        if (pso->poxa == 0) return;
    }
    if (pso->poxa != 0) {
        FreeSwMqList__FP2SWP2MQ(&B_003DD490, pso->poxa->pcontact);
        pso->poxa->pcontact = 0;
    }
}
