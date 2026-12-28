#include "sly2.h"
#include "bislayout.h"
#include "alloc.h"
#include "acr.h"
extern "C" {
void *AllocateZeroedFrontMemory(ALLOCREQ *);
}
extern "C" void LoadAcrblFromBrx(ACRBL *pacrb, BufferedStream *pbis)
{
    int ckey = pbis->ReadU16();
    ALLOCREQ req;
    req.cb = ckey * sizeof(KEYBL);
    req.cbAlign = 0x10;
    pacrb->ckey = ckey;
    pacrb->akey = (KEYBL *)AllocateZeroedFrontMemory(&req);
    for (int ikey = 0; ikey < pacrb->ckey; ikey++) {
        KEYBL *pkey = pacrb->akey + ikey;
        int frame = pbis->ReadU16();
        pkey->t = frame * ACR_FRAME_SECONDS;
        pbis->ReadVector3((VECTOR *)&pkey->pos);
        pbis->ReadVector3((VECTOR *)&pkey->tan);
    }
}
