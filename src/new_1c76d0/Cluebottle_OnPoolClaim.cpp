// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"

extern "C" {
struct SO;
void SO_OnPoolClaim(SO *so, void *pool);

void Cluebottle_OnPoolClaim(DPRIZE *pdprize, void *pv) {
    SO_OnPoolClaim(pdprize, pv);
    pdprize->SetDprizes(DPRIZES_IDLE);
}
}
