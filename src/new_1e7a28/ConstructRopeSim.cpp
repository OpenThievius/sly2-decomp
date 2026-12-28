// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "vu0inline.h"
#include "crv.h"
#include "ropesim.h"
#include "xf.h"
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);
extern "C" void RemeasureRopeSim(struct ROPESIM *prope);
extern "C" XF g_xfIdentity;

static inline QW TransformPointByMatrix(QW v, const MATRIX4 &matrix)
{
    return TransformPoint(v, matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]);
}

extern "C" ROPESIM *ConstructRopeSim(ROPESIM *prope, CRV *pcrv)
{
    prope->pcrv = pcrv;
    prope->mode = -1;
    ALLOCREQ request;
    request.cbAlign = 0x10;
    request.cb = pcrv->ccv * sizeof(QW);
    prope->apos = (QW *)AllocateZeroedFrontMemory(&request);
    request.cbAlign = 0x10;
    request.cb = pcrv->ccv * sizeof(QW);
    prope->avel = (QW *)AllocateZeroedFrontMemory(&request);
    request.cbAlign = 0x10;
    request.cb = pcrv->ccv * sizeof(float);
    void *pvArc = AllocateZeroedFrontMemory(&request);
    ((VECTOR *)&prope->accGravity)->z = -1750.0f;
    prope->as = (float *)pvArc;
    prope->rDamping = 3.0f;
    prope->bendSpring = 500.0f;
    prope->bendDamping = 5.0f;
    ((VECTOR *)&prope->accGravity)->x = 0.0f;
    ((VECTOR *)&prope->accGravity)->y = 0.0f;
    CRV *pcrvRope = prope->pcrv;
    prope->capacity = pcrvRope->ccv;
    prope->dsNode = 300.0f;
    MATRIX4 *pmatWorld = (MATRIX4 *)pcrvRope->PmatWorld();
    for (int icv = 0; icv < prope->pcrv->ccv; icv++)
        prope->apos[icv] = TransformPointByMatrix(prope->pcrv->apos[icv], *pmatWorld);
    prope->pxfEnd = &g_xfIdentity;
    prope->pxfStart = &g_xfIdentity;
    CRV *pcrvEnd = prope->pcrv;
    if (pcrvEnd->ccv > 0) {
        QW *apos = prope->apos;
        prope->posStart = apos[0];
        prope->posEnd = apos[pcrvEnd->ccv - 1];
    }
    RemeasureRopeSim(prope);
    return prope;
}
