// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "crv.h"
#include "dl.h"

extern SW g_sw;

extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
struct LO;
void RemoveAloHierarchy(LO *plo);

void RemoveCrv(struct CRV *crv) {
    RemoveAloHierarchy(crv);
    RemoveDlEntry(&g_sw.dlCrv, crv);
}
}
