// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"
#include "swfind.h"

extern "C" {
extern SW g_sw;
struct SO;
void PostSoLoad(SO *pso);
struct LO;
struct SW;
LO *PloFindSwObjectByClass(SW *psw, int grffso, int cid, LO *ploContext);
}
extern "C" void PostDprizeLoad(DPRIZE *pdprize)
{
    PostSoLoad(pdprize);
    LO *ploShadow = PloFindSwObjectByClass(&g_sw, 1, 0x12, pdprize);
    pdprize->ploShadow = ploShadow;
    if (ploShadow != 0) {
        ploShadow->Remove();
    }
    if (pdprize->aoidploGlint[0].oid != -1)
        pdprize->aoidploGlint[0].plo = PloFindSwObject_thunk(&g_sw, 4, pdprize->aoidploGlint[0].oid, pdprize);
    if (pdprize->aoidploGlint[1].oid != -1)
        pdprize->aoidploGlint[1].plo = PloFindSwObject_thunk(&g_sw, 4, pdprize->aoidploGlint[1].oid, pdprize);
    if (pdprize->aoidploGlint[2].oid != -1)
        pdprize->aoidploGlint[2].plo = PloFindSwObject_thunk(&g_sw, 4, pdprize->aoidploGlint[2].oid, pdprize);
    if (pdprize->aoidploB[0].oid != -1)
        pdprize->aoidploB[0].plo = PloFindSwObject_thunk(&g_sw, 4, pdprize->aoidploB[0].oid, pdprize);
    if (pdprize->aoidploB[1].oid != -1)
        pdprize->aoidploB[1].plo = PloFindSwObject_thunk(&g_sw, 4, pdprize->aoidploB[1].oid, pdprize);
    if (pdprize->aoidploB[2].oid != -1)
        pdprize->aoidploB[2].plo = PloFindSwObject_thunk(&g_sw, 4, pdprize->aoidploB[2].oid, pdprize);
    pdprize->SetDprizes(pdprize->dprizesInitial);
}
