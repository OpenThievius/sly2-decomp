// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "asega.h"

extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);

/* sets the apply the ASEG makes of itself once loaded */
extern "C" void SetAsegDefault(ASEG *paseg, int grfapl, float tLocal, float svtLocal)
{
    ALLOCREQ req;
    req.cb = sizeof(ASEGDEFAULT);
    req.cbAlign = 0x10;
    ASEGDEFAULT *pdefault = (ASEGDEFAULT *)PvAllocSwImpl__Fi(&req);
    paseg->pdefault = pdefault;
    pdefault->tLocal = tLocal;
    pdefault->svtLocal = svtLocal;
    pdefault->grfapl = grfapl;
}
