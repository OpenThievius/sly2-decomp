// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "classinfo.h"
extern "C" LO *PloNew(int, int, int, int);
extern "C" LO *PloCloneLo(LO *plo, int paloParent) {
    if (plo == 0)
        return 0;
    CLASSINFO *pclassinfo = plo->Slot6();
    LO *ploClone = PloNew(pclassinfo->cid, paloParent, plo->oid, -1);
    ploClone->CloneVirtual(plo);
    return ploClone;
}
