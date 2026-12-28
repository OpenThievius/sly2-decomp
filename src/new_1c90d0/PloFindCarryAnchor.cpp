// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "carrypart.h"
#include "jt.h"
#include "sw.h"
extern "C" SW g_sw;
extern "C" int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
/* The first anchor (class 0x14) found from ploContext that this player may use, or 0 */
extern "C" CARRYANCHOR *PloFindCarryAnchor(JT *pjt, LO *ploContext)
{
    CARRYANCHOR *aplo[4];
    int cplo = CploFindSwObjectsByClass(&g_sw, 0x401, 0x14, ploContext, 4, (LO **)aplo);
    for (int iplo = 0; iplo < cplo; iplo++) {
        if (aplo[iplo]->grfPlayers & pjt->field_0x1000)
            return aplo[iplo];
    }
    return 0;
}
