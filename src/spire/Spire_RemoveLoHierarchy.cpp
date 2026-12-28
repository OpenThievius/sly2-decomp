/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "spire.h"
extern SW B_003DD490;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
void RemoveLoHierarchy(SPIRE *pspire);
struct DL;

void Spire_RemoveLoHierarchy(SPIRE *pspire) {
    RemoveLoHierarchy(pspire);
    RemoveDlEntry(&B_003DD490.dlSpire, pspire);
}
}
