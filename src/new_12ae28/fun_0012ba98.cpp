#include "sly2.h"
struct Bis;
#include "alloc.h"
struct KEY2 { float pos[3]; float t; float vec[4]; };
struct ACRB2 { int pad0; int ckey; KEY2 *akey; };
extern "C" {
void ReadBufferedVector3(Bis *, VECTOR *);
unsigned short ReadBufferedU16(Bis *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
}
extern "C" void func_0012BA98(ACRB2 *pacrb, Bis *pbis)
{
    int ckey = ReadBufferedU16(pbis);
    ALLOCREQ req;
    req.cb = ckey * 0x20;
    req.cbAlign = 0x10;
    pacrb->ckey = ckey;
    pacrb->akey = (KEY2 *)AllocateZeroedFrontMemory(&req);
    for (int ikey = 0; ikey < pacrb->ckey; ikey++) {
        KEY2 *pkey = pacrb->akey + ikey;
        int frame = ReadBufferedU16(pbis);
        pkey->t = frame * (1.0f / 60.0f);
        ReadBufferedVector3(pbis, (VECTOR *)pkey->pos);
        ReadBufferedVector3(pbis, (VECTOR *)pkey->vec);
    }
}
