// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "carrypart.h"
#include "jt.h"
#include "sw.h"
extern "C" SW B_003DD490;
extern "C" int CploFindSwObjectsByClass(SW *, int, int, LO *, int, CARRYANCHOR **);
/* The first anchor (class 0x14) found from ploContext that this player may use, or 0 */
extern "C" CARRYANCHOR *func_001CCA40(JT *pjt, LO *ploContext)
{
    CARRYANCHOR *aplo[4];
    int cplo = CploFindSwObjectsByClass(&B_003DD490, 0x401, 0x14, ploContext, 4, aplo);
    for (int iplo = 0; iplo < cplo; iplo++) {
        if (aplo[iplo]->grfPlayers & pjt->field_0x1000)
            return aplo[iplo];
    }
    return 0;
}
