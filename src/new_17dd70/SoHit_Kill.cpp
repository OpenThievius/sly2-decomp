#include "sohit.h"
#include "sly2.h"
#include "wkr.h"
extern "C" QW PosLoWorld(void *);
extern "C" struct SO *PaloAbsorbWkr(WKR *);
extern "C" void SendEmptyMessage(void *);
extern "C" void SoHit_Kill(SOHIT *so, void *victim)
{
    if (victim != 0 && so->dhp != 0) {
        WKR wkr;
        memset(&wkr, 0, sizeof(WKR));
        wkr.ploTarget = (LO *)victim;
        wkr.psoSource = so;
        wkr.pos = PosLoWorld(so);
        wkr.vel = so->GetVelocityVec();
        wkr.damage = -so->dhp;
        wkr.grftak = 0x100;
        PaloAbsorbWkr(&wkr);
    }
    if (so->pexpl != 0)
        SendEmptyMessage(so->pexpl);
    so->Remove();
}
