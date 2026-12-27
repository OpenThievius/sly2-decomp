// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"

extern "C" {
struct SO;
void func_001CB518(SO *so, void *pool);

void func_001C7E68(DPRIZE *pdprize, void *pv) {
    func_001CB518(pdprize, pv);
    pdprize->SetDprizes(DPRIZES_IDLE);
}
}
