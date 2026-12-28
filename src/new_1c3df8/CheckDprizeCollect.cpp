// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"
#include "sw.h"
#include "clock.h"
#include "po.h"

extern "C" {
extern SW g_sw;
int CpmagnetFindSwCollectors(SW *psw, int cpmagnetMax, void **apmagnet);
int FCheckDprizeMagnet(DPRIZE *pdprize, MAGNET *pmagnet);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
}

extern "C" void CheckDprizeCollect(DPRIZE *pdprize)
{
    if (pdprize->collectable == 0)
        return;
    if (pdprize->tExpire < g_2dded0.t) {
        pdprize->SetDprizes(DPRIZES_COLLECTED);
        return;
    }
    void *apmagnet[16];
    int cpmagnet = CpmagnetFindSwCollectors(&g_sw, 16, apmagnet);
    for (int ipmagnet = 0; ipmagnet < cpmagnet; ipmagnet++) {
        if (ipmagnet > 0 && !FIsBasicDerivedFrom(pdprize, 0x5B))
            break;
        if (FCheckDprizeMagnet(pdprize, (MAGNET *)apmagnet[ipmagnet]))
            break;
    }
}
