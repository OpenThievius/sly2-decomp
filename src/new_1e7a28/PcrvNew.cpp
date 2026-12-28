// SPDX-License-Identifier: GPL-3.0-or-later
void *memset(void *, int, unsigned int);
#include "alloc.h"
#include "crv.h"
extern "C" LO *PloNew(int cid, SO *paloParent, int oid, int isplice);
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);

extern "C" CRV *PcrvNew(int oid, int ccv)
{
    CRV *pcrv = (CRV *)PloNew(10, 0, oid, -1);
    float *pmat = pcrv->mat;
    pcrv->crvk = 0;
    pcrv->closed = 0;
    memset(pmat, 0, sizeof(pcrv->mat));
    pmat[15] = 1.0f;
    pmat[10] = 1.0f;
    pmat[5] = 1.0f;
    pmat[0] = 1.0f;
    ALLOCREQ request;
    request.cb = ccv * sizeof(float);
    request.cbAlign = 0x10;
    pcrv->au = (float *)PvAllocSwImpl__Fi(&request);
    for (int icv = 0; icv < ccv; icv++)
        pcrv->au[icv] = (float)icv;
    request.cb = ccv * sizeof(float);
    request.cbAlign = 0x10;
    pcrv->as = (f32 *)PvAllocSwImpl__Fi(&request);
    request.cb = ccv * sizeof(QW);
    request.cbAlign = 0x10;
    pcrv->apos = (QW *)PvAllocSwImpl__Fi(&request);
    return pcrv;
}
