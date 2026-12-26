// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "vu0inline.h"
#include "crv.h"
#include "ropesim.h"
#include "xf.h"
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);
extern "C" void RemeasureRopeSim(ROPESIM *);
extern "C" XF D_002C44F0;

static inline QW TransformByRows(QW *rows, QW *source)
{
    return TransformPoint(*source, rows[0], rows[1], rows[2], rows[3]);
}

ROPESIM *ConstructRopeSim(ROPESIM *prope, CRV *pcrv)
{
    prope->pcrv = pcrv;
    prope->mode = -1;
    ALLOCREQ request;
    request.cbAlign = 0x10;
    request.cb = pcrv->ccv << 4;
    prope->apos = (QW *)AllocateZeroedFrontMemory(&request);
    request.cbAlign = 0x10;
    request.cb = pcrv->ccv << 4;
    prope->avel = (QW *)AllocateZeroedFrontMemory(&request);
    request.cbAlign = 0x10;
    request.cb = pcrv->ccv << 2;
    void *pvArc = AllocateZeroedFrontMemory(&request);
    ((VECTOR *)&prope->accGravity)->z = -1750.0f;
    prope->as = (float *)pvArc;
    prope->rDamping = 3.0f;
    prope->bendSpring = 500.0f;
    prope->bendDamping = 5.0f;
    ((VECTOR *)&prope->accGravity)->x = 0.0f;
    ((VECTOR *)&prope->accGravity)->y = 0.0f;
    CRV *crv = prope->pcrv;
    prope->capacity = crv->ccv;
    prope->dsNode = 300.0f;
    QW *mat = (QW *)crv->PmatWorld();
    for (int icv = 0; icv < prope->pcrv->ccv; icv++) {
        int offset = icv << 4;
        QW *ppos = (QW *)(offset + (sptr)prope->pcrv->apos);
        QW *pdest = (QW *)(offset + (sptr)prope->apos);
        *pdest = TransformByRows(mat, ppos);
    }
    prope->pxfEnd = &D_002C44F0;
    prope->pxfStart = &D_002C44F0;
    CRV *crv2 = prope->pcrv;
    if (crv2->ccv > 0) {
        QW *apos = prope->apos;
        prope->posStart = apos[0];
        prope->posEnd = apos[crv2->ccv - 1];
    }
    RemeasureRopeSim(prope);
    return prope;
}
