#include "bis.h"
#include "alloc.h"
#include "crv.h"
extern "C" {
void ReadBufferedStreamBytes(BufferedStream *, int, void *);
void LoadOptionsFromBrx__FPvP14BufferedStream(void *, BufferedStream *);
void LoadXfmBaseFromBrx(CRV *, BufferedStream *);
void MeasureCrv(CRV *);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
}
extern "C" void LoadCrvFromBrx(CRV *pcrv, BufferedStream *pbis)
{
    ALLOCREQ req;
    int index;
    LoadXfmBaseFromBrx(pcrv, pbis);
    pcrv->crvk = pbis->ReadS8();
    pcrv->closed = pbis->ReadS8();
    pcrv->ccv = pbis->ReadU16();
    req.cb = pcrv->ccv * 4;
    req.cbAlign = 0x10;
    pcrv->au = (f32 *)PvAllocSwImpl__Fi(&req);
    req.cb = pcrv->ccv * 4;
    req.cbAlign = 0x10;
    pcrv->as = (f32 *)PvAllocSwImpl__Fi(&req);
    req.cb = pcrv->ccv * 0x10;
    req.cbAlign = 0x10;
    pcrv->apos = (QW *)PvAllocSwImpl__Fi(&req);
    ReadBufferedStreamBytes(pbis, pcrv->ccv * 4, pcrv->au);
    for (index = 0; index < pcrv->ccv; index++)
        pbis->ReadVector3((VECTOR *)&pcrv->apos[index]);
    if (pcrv->crvk != 0) {
        req.cb = pcrv->ccv * 0x10;
        req.cbAlign = 0x10;
        pcrv->field_0x140 = (QW *)PvAllocSwImpl__Fi(&req);
        req.cb = pcrv->ccv * 0x10;
        req.cbAlign = 0x10;
        pcrv->field_0x144 = (QW *)PvAllocSwImpl__Fi(&req);
        for (index = 0; index < pcrv->ccv; index++)
            pbis->ReadVector3((VECTOR *)&pcrv->field_0x140[index]);
        for (index = 0; index < pcrv->ccv; index++)
            pbis->ReadVector3((VECTOR *)&pcrv->field_0x144[index]);
    }
    LoadOptionsFromBrx__FPvP14BufferedStream(pcrv, pbis);
    MeasureCrv(pcrv);
}
