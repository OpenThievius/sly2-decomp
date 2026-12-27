#include "sohit.h"
#include "sly2.h"
#include "wkr.h"
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" SO *PaloAbsorbWkr(WKR *pwkr);
extern "C" void SendEmptyMessage(void *);
extern "C" void SoHit_Kill(SOHIT *psohit, void *victim)
{
    if (victim != 0 && psohit->dhp != 0) {
        WKR wkr;
        memset(&wkr, 0, sizeof(WKR));
        wkr.ploTarget = (LO *)victim;
        wkr.psoSource = psohit;
        wkr.pos = PosLoWorld(psohit);
        wkr.vel = psohit->GetVelocityVec();
        wkr.damage = -psohit->dhp;
        wkr.grftak = 0x100;
        PaloAbsorbWkr(&wkr);
    }
    if (psohit->pexpl != 0)
        SendEmptyMessage(psohit->pexpl);
    psohit->Remove();
}
