// SPDX-License-Identifier: GPL-3.0-or-later
#include "alo.h"
#include "asega.h"
#include "sw.h"
#include "xf.h"

extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" SW g_sw;

extern "C" void BindAsegChn(ASEG *paseg, ALO *paloRoot, ASEGCHN *pchn, SO **ppso, XF **ppxf)
{
    if (paloRoot != 0)
        *ppso = (SO *)PloFindSwObject_thunk(&g_sw, 1, pchn->oid, paloRoot);
    else
        *ppso = (SO *)PloFindSwObject_thunk(&g_sw, 4, pchn->oid, paseg);
    if (*ppso == 0)
        *ppxf = 0;
    else
        *ppxf = (XF *)(*ppso)->PxfFromRef(pchn->ixf);
}
