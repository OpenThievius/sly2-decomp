// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" int g_acidExcluded0013b1c8[4];

/* Whether neither the object nor any of its parents is of one of the four classes of g_acidExcluded0013b1c8. */
extern "C" int func_0013B1C8(int arg0, LO *plo)
{
    while (plo) {
        for (unsigned icid = 0; icid < 4; icid++) {
            if (FIsBasicDerivedFrom(plo, g_acidExcluded0013b1c8[icid]))
                return 0;
        }
        plo = plo->psoParent;
    }
    return 1;
}
