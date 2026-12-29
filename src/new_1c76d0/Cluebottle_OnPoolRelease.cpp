// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"

extern "C" {
struct SO;
void SO_OnPoolRelease(SO *so, void *pool);

void Cluebottle_OnPoolRelease(DPRIZE *pdprize, void *pv) {
    SO_OnPoolRelease(pdprize, pv);
    pdprize->SetDprizes(DPRIZES_NONE);
}
}
