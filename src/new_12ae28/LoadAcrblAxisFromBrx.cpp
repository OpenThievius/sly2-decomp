#include "sly2.h"
#include "bislayout.h"
#include "alloc.h"
#include "acr.h"
void *PvAllocSwImpl(ALLOCREQ *);
extern "C" void LoadAcrblAxisFromBrx(ACRAXIS *acr, BufferedStream *pbis)
{
    int ikey;
    pbis->ReadVector3((VECTOR *)acr->adefault);
    int ckey = pbis->ReadU16();
    ALLOCREQ req;
    req.cb = ckey << 2;
    req.cbAlign = 0x10;
    acr->ckey = ckey;
    acr->atime = (float *)PvAllocSwImpl(&req);
    for (ikey = 0; ikey < acr->ckey; ikey++) {
        int frame = pbis->ReadU16();
        acr->atime[ikey] = (float)frame * ACR_FRAME_SECONDS;
    }
    int maskAxes = pbis->ReadU8();
    int bit = 1;
    for (int iaxis = 0; iaxis < 3; iaxis++, bit <<= 1) {
        if ((bit & maskAxes) == 0)
            continue;
        req.cbAlign = 0x10;
        req.cb = acr->ckey << 3;
        float *apg = (float *)PvAllocSwImpl(&req);
        acr->aaxis[iaxis] = apg;
        for (ikey = 0; ikey < acr->ckey; ikey++) {
            apg[ikey * 2] = pbis->ReadFloat();
            apg[ikey * 2 + 1] = pbis->ReadFloat();
        }
    }
}
