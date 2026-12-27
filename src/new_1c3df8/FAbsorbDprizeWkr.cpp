// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"
#include "jtzappart.h"

extern "C" int FAbsorbDprizeWkr(DPRIZE *pdprize, ZPD *pzpd)
{
    if (pdprize->collectable != 0) {
        if (pzpd->grf & 8) {
            pdprize->SetDprizes(DPRIZES_COLLECTED);
            return 1;
        }
        return 0;
    }
    return 0;
}
