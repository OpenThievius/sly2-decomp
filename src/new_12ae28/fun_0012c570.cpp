#include "sly2.h"
struct BufferedStream;
#include "alloc.h"
#include "acr.h"
extern "C" {
void ReadBufferedVector3(BufferedStream *s, VECTOR *v);
unsigned ReadBufferedU16(BufferedStream *s);
unsigned ReadBufferedU8(BufferedStream *s);
float ReadBufferedFloat(BufferedStream *s);
}
void *PvAllocSwImpl(ALLOCREQ *);
void func_0012C570(ACRAXIS *acr, BufferedStream *bis)
{
    int ikey;
    ReadBufferedVector3(bis, (VECTOR *)acr->adefault);
    int ckey = ReadBufferedU16(bis);
    ALLOCREQ req;
    req.cb = ckey << 2;
    req.cbAlign = 0x10;
    acr->ckey = ckey;
    acr->atime = (float *)PvAllocSwImpl(&req);
    for (ikey = 0; ikey < acr->ckey; ikey++) {
        int frame = ReadBufferedU16(bis);
        acr->atime[ikey] = (float)frame * (1.0f / 60.0f);
    }
    unsigned grf = ReadBufferedU8(bis);
    int bit = 1;
    for (int iaxis = 0; iaxis < 3; iaxis++, bit <<= 1) {
        if ((bit & grf) == 0)
            continue;
        req.cbAlign = 0x10;
        req.cb = acr->ckey << 3;
        float *apg = (float *)PvAllocSwImpl(&req);
        acr->aaxis[iaxis] = apg;
        for (ikey = 0; ikey < acr->ckey; ikey++) {
            apg[ikey * 2] = ReadBufferedFloat(bis);
            apg[ikey * 2 + 1] = ReadBufferedFloat(bis);
        }
    }
}
