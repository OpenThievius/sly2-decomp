// SPDX-License-Identifier: GPL-3.0-or-later
#include "asega.h"
#include "sw.h"

struct LO;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" SW g_sw;
extern "C" void FindAsegPartTarget(ASEG *paseg, LO *ploRoot, ASEGPART *ppart, LO **pplo, unsigned *pnTarget)
{
    if (ploRoot != 0)
        *pplo = PloFindSwObject_thunk(&g_sw, 1, ppart->oid, ploRoot);
    else
        *pplo = PloFindSwObject_thunk(&g_sw, 4, ppart->oid, paseg);
    if (*pplo == 0)
        *pnTarget = 0;
    else
        *pnTarget = (*pplo)->FReturnFalse(ppart->ipart);
}
