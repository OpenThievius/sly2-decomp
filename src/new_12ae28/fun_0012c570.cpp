#include "sly2.h"
struct Bis;
#include "alloc.h"
struct Acr { int pad0; int ckey; float *at; float *apg[3]; float pad[2]; VECTOR def; };
extern "C" {
void ReadBufferedVector3(Bis *s, VECTOR *v);
unsigned ReadBufferedU16(Bis *s);
unsigned ReadBufferedU8(Bis *s);
float ReadBufferedFloat(Bis *s);
}
void *PvAllocSwImpl(ALLOCREQ *);
void func_0012C570(Acr *acr, Bis *bis)
{
    int ikey;
    ReadBufferedVector3(bis, &acr->def);
    int ckey = ReadBufferedU16(bis);
    ALLOCREQ req;
    req.cb = ckey << 2;
    req.cbAlign = 0x10;
    acr->ckey = ckey;
    acr->at = (float *)PvAllocSwImpl(&req);
    for (ikey = 0; ikey < acr->ckey; ikey++) {
        int frame = ReadBufferedU16(bis);
        acr->at[ikey] = (float)frame * (1.0f / 60.0f);
    }
    unsigned grf = ReadBufferedU8(bis);
    int bit = 1;
    for (int iaxis = 0; iaxis < 3; iaxis++, bit <<= 1) {
        if ((bit & grf) == 0)
            continue;
        req.cbAlign = 0x10;
        req.cb = acr->ckey << 3;
        float *apg = (float *)PvAllocSwImpl(&req);
        acr->apg[iaxis] = apg;
        for (ikey = 0; ikey < acr->ckey; ikey++) {
            apg[ikey * 2] = ReadBufferedFloat(bis);
            apg[ikey * 2 + 1] = ReadBufferedFloat(bis);
        }
    }
}
