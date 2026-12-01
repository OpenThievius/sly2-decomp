// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jtzap.h"
#include "alloc.h"
extern "C" char D_002BFA30[];
void *PvAllocSwCopyImpl(ALLOCREQ *, void *);
extern "C" XF *func_001F4C58(JT *, int, int);
void PostJtLoadZap(JTZAP *pzap)
{
    ALLOCREQ req;
    int i;
    pzap->cpoint = 7;
    req.cb = 0x54;
    req.cbAlign = 0x10;
    pzap->apoint = (ZAPPOINT *)PvAllocSwCopyImpl(&req, D_002BFA30);
    for (i = 0; i < pzap->cpoint; i++) {
        ZAPPOINT *ppoint = &pzap->apoint[i];
        ppoint->pxf = func_001F4C58(pzap->pjt, ppoint->oid, 6);
    }
}
