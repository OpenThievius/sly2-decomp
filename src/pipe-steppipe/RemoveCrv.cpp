// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "crv.h"
#include "dl.h"

extern SW B_003DD490;

extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
struct LO;
void RemoveAloHierarchy(LO *plo);

void RemoveCrv(struct CRV *crv) {
    RemoveAloHierarchy(crv);
    RemoveDlEntry(&B_003DD490.dlCrv, crv);
}
}
