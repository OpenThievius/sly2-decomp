#include "sly2.h"
#include "bislayout.h"
#include "alloc.h"
#include "acr.h"
extern "C" {
void *AllocateZeroedFrontMemory(ALLOCREQ *);
}
extern "C" void LoadAcrbFromBrx(ACRB *pacrb, BufferedStream *pbis)
{
    int ckey = pbis->ReadU16();
    ALLOCREQ req;
    req.cb = ckey * sizeof(KEYB);
    req.cbAlign = 0x10;
    pacrb->ckey = ckey;
    pacrb->akey = (KEYB *)AllocateZeroedFrontMemory(&req);
    for (int ikey = 0; ikey < pacrb->ckey; ikey++) {
        KEYB *pkey = pacrb->akey + ikey;
        int frame = pbis->ReadU16();
        pkey->t = frame * ACR_FRAME_SECONDS;
        pbis->ReadVector3((VECTOR *)&pkey->pos);
        pbis->ReadVector3((VECTOR *)&pkey->in);
        pbis->ReadVector3((VECTOR *)&pkey->out);
    }
}
