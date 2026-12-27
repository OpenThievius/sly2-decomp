// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "sw.h"
#include "dprize.h"
struct LO;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" LO *PloLeaseCloneObject(LO *, int);
extern "C" void LockLeaseOfPlo(LO *, LO *);
int func_001C6CE8(SW *psw, int cid, int cprize, LO **applo)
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
        LO *plo = PloLeaseCloneObject(ploTemplate, 0);
        if (plo == 0)
            break;
        cplo++;
        static_cast<DPRIZE *>(plo)->SetDprizes(DPRIZES_HIDDEN);
        LockLeaseOfPlo(ploTemplate, plo);
        applo[iprize] = plo;
    }
    return cplo;
}
