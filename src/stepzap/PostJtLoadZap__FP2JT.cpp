// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jtzap.h"
#include "alloc.h"
extern "C" char g_azappointDefault[];
void *PvAllocSwCopyImpl(ALLOCREQ *, void *);
struct XF;
struct SO;
extern "C" XF *PxfFindSo(SO *pso, int oid, int dof);
void PostJtLoadZap(JTZAP *pzap)
{
    ALLOCREQ req;
    pzap->cpoint = 7;
    req.cb = pzap->cpoint * sizeof(ZAPPOINT);
    req.cbAlign = 0x10;
    pzap->apoint = (ZAPPOINT *)PvAllocSwCopyImpl(&req, g_azappointDefault);
    for (int i = 0; i < pzap->cpoint; i++) {
        ZAPPOINT *ppoint = &pzap->apoint[i];
        ppoint->pxf = PxfFindSo(pzap->pjt, ppoint->oid, 6);
    }
}
