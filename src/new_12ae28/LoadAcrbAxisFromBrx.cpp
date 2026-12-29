#include "sly2.h"
#include "alloc.h"
#include "bislayout.h"
#include "acr.h"
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);

extern "C" void LoadAcrbAxisFromBrx(ACRAXIS *pacr, BufferedStream *pbis)
{
    int ikey;
    pbis->ReadVector3((VECTOR *)pacr->adefault);
    int ckey = pbis->ReadU16();
    ALLOCREQ allocreq;
    allocreq.cb = ckey << 2;
    allocreq.cbAlign = 0x10;
    pacr->ckey = ckey;
    pacr->atime = (float *)PvAllocSwImpl__Fi(&allocreq);
    for (ikey = 0; ikey < pacr->ckey; ikey++) {
        int frame = pbis->ReadU16();
        pacr->atime[ikey] = (float)frame * ACR_FRAME_SECONDS;
    }
    int maskAxes = pbis->ReadU8();
    int bit = 1;
    for (int iaxis = 0; iaxis < 3; iaxis++, bit <<= 1) {
        if ((bit & maskAxes) == 0)
            continue;
        allocreq.cb = pacr->ckey * 12;
        allocreq.cbAlign = 0x10;
        float *apg = (float *)PvAllocSwImpl__Fi(&allocreq);
        pacr->aaxis[iaxis] = apg;
        for (ikey = 0; ikey < pacr->ckey; ikey++) {
            apg[ikey * 3 + 0] = pbis->ReadFloat();
            apg[ikey * 3 + 1] = pbis->ReadFloat();
            apg[ikey * 3 + 2] = pbis->ReadFloat();
        }
    }
}
