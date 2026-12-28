// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"
#include "sw.h"
#include "clock.h"

extern "C" {
extern SW B_003DD490;
int func_001C4BD8(SW *psw, int cpmagnetMax, void **apmagnet);
int func_001C5B20(DPRIZE *pdprize, void *pmagnet);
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
    int cpmagnet = func_001C4BD8(&B_003DD490, 16, apmagnet);
    for (int ipmagnet = 0; ipmagnet < cpmagnet; ipmagnet++) {
        if (ipmagnet > 0 && !FIsBasicDerivedFrom(pdprize, 0x5B))
            break;
        if (func_001C5B20(pdprize, apmagnet[ipmagnet]))
            break;
    }
}
