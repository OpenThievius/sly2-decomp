// SPDX-License-Identifier: GPL-3.0-or-later
#include "clonepool.h"
#include "sly2.h"
#include "so.h"
#include "sw.h"
#include "dprize.h"
struct LO;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" LO *PloLeaseCloneObject(CLONEPOOL *ppool, int fTakeInWorld);
extern "C" void LockLeaseOfPlo(CLONEPOOL *pool, LO *plo);
int CpdprizeLeaseSwDprizes(SW *psw, int cid, int cprize, LO **applo)
{
    int cplo;
    if (cprize == 0)
        return 0;
    int oid;
    switch (cid) {
    case 0x5B:
        oid = 0x2B3;
        break;
    case 0x5D:
        oid = 0x2B4;
        break;
    default:
        return 0;
    }
    LO *ploTemplate = PloFindSwObject_thunk(psw, 5, oid, 0);
    if (ploTemplate == 0)
        return 0;
    cplo = 0;
    for (int iprize = 0; iprize < cprize; iprize++) {
        LO *plo = PloLeaseCloneObject((CLONEPOOL *)ploTemplate, 0);
        if (plo == 0)
            break;
        cplo++;
        static_cast<DPRIZE *>(plo)->SetDprizes(DPRIZES_HIDDEN);
        LockLeaseOfPlo((CLONEPOOL *)ploTemplate, plo);
        applo[iprize] = plo;
    }
    return cplo;
}
