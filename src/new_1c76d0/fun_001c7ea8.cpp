// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"

extern "C" {
struct SO;
void func_001CB5D0(SO *so, void *pool);

void func_001C7EA8(DPRIZE *pdprize, void *pv) {
    func_001CB5D0(pdprize, pv);
    pdprize->SetDprizes(DPRIZES_NONE);
}
}
