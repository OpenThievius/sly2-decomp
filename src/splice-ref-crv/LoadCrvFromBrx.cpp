// SPDX-License-Identifier: GPL-3.0-or-later
#include "bis.h"
#include "alloc.h"
#include "crv.h"
struct XFM;
extern "C" {
void ReadBufferedStreamBytes(BufferedStream *, int, void *);
extern "C" void LoadOptionsFromBrx__FPvP14BufferedStream(BASIC *pvObject, BufferedStream *pbis);
void LoadXfmBaseFromBrx(XFM *pxfm, BufferedStream *pbis);
void MeasureCrv(CRV *);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
}
extern "C" void LoadCrvFromBrx(CRV *pcrv, BufferedStream *pbis)
{
    ALLOCREQ req;
    int icv;
    LoadXfmBaseFromBrx((XFM *)pcrv, pbis);
    pcrv->crvk = pbis->ReadS8();
    pcrv->closed = pbis->ReadS8();
    pcrv->ccv = pbis->ReadU16();
    req.cb = pcrv->ccv * sizeof(f32);
    req.cbAlign = 0x10;
    pcrv->au = (f32 *)PvAllocSwImpl__Fi(&req);
    req.cb = pcrv->ccv * sizeof(f32);
    req.cbAlign = 0x10;
    pcrv->as = (f32 *)PvAllocSwImpl__Fi(&req);
    req.cb = pcrv->ccv * sizeof(QW);
    req.cbAlign = 0x10;
    pcrv->apos = (QW *)PvAllocSwImpl__Fi(&req);
    ReadBufferedStreamBytes(pbis, pcrv->ccv * sizeof(f32), pcrv->au);
    for (icv = 0; icv < pcrv->ccv; icv++)
        pbis->ReadVector3((VECTOR *)&pcrv->apos[icv]);
    if (pcrv->crvk != 0) {
        req.cb = pcrv->ccv * sizeof(QW);
        req.cbAlign = 0x10;
        pcrv->field_0x140 = (QW *)PvAllocSwImpl__Fi(&req);
        req.cb = pcrv->ccv * sizeof(QW);
        req.cbAlign = 0x10;
        pcrv->field_0x144 = (QW *)PvAllocSwImpl__Fi(&req);
        for (icv = 0; icv < pcrv->ccv; icv++)
            pbis->ReadVector3((VECTOR *)&pcrv->field_0x140[icv]);
        for (icv = 0; icv < pcrv->ccv; icv++)
            pbis->ReadVector3((VECTOR *)&pcrv->field_0x144[icv]);
    }
    LoadOptionsFromBrx__FPvP14BufferedStream(pcrv, pbis);
    MeasureCrv(pcrv);
}
