#include "sly2.h"
struct Bis;
#include "alloc.h"
#include "acr.h"
extern "C" {
void ReadBufferedVector3(Bis *, VECTOR *);
unsigned short ReadBufferedU16(Bis *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
}
extern "C" void LoadAcrbFromBrx(ACRB *pacrb, Bis *pbis)
{
    int ckey = ReadBufferedU16(pbis);
    ALLOCREQ req;
    req.cb = ckey * 0x30;
    req.cbAlign = 0x10;
    pacrb->ckey = ckey;
    pacrb->akey = (KEYB *)AllocateZeroedFrontMemory(&req);
    for (int ikey = 0; ikey < pacrb->ckey; ikey++) {
        KEYB *pkey = pacrb->akey + ikey;
        int frame = ReadBufferedU16(pbis);
        pkey->t = frame * (1.0f / 60.0f);
        ReadBufferedVector3(pbis, (VECTOR *)&pkey->pos);
        ReadBufferedVector3(pbis, (VECTOR *)&pkey->in);
        ReadBufferedVector3(pbis, (VECTOR *)&pkey->out);
    }
}
