/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "crv.h"
#include "dl.h"
extern SW B_003DD490;
extern "C" {

void RemoveAloHierarchy(struct CRV *crv);
void RemoveDlEntry(struct DL *, void *);

void RemoveCrv(struct CRV *crv) {
    RemoveAloHierarchy(crv);
    RemoveDlEntry(&B_003DD490.dlCrv, crv);
}
}
