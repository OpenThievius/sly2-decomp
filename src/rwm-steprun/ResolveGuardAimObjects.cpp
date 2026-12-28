// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
struct SW;
extern SW B_003DD490;
extern "C" int PloFindSwObject_thunk(SW *, int, int, STEPGUARD *);

extern "C" void ResolveGuardAimObjects(STEPGUARD *pguard)
{
    pguard->cfound = 0;
    for (int index = 0; index < pguard->caoid; index++) {
        int plo = PloFindSwObject_thunk(&B_003DD490, 4, pguard->aoid[index], pguard);
        if (plo != 0) {
            int count = pguard->cfound;
            pguard->afound[count] = plo;
            pguard->cfound = count + 1;
        }
    }
}
