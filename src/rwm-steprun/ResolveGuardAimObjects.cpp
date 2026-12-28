// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
struct SW;
extern SW g_sw;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);

extern "C" void ResolveGuardAimObjects(STEPGUARD *pguard)
{
    pguard->cfound = 0;
    for (int index = 0; index < pguard->caoid; index++) {
        LO *plo = PloFindSwObject_thunk(&g_sw, 4, pguard->aoid[index], pguard);
        if (plo != 0) {
            int count = pguard->cfound;
            pguard->afound[count] = plo;
            pguard->cfound = count + 1;
        }
    }
}
