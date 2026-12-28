/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "spire.h"
extern SW g_sw;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
void RemoveLoHierarchy(SPIRE *pspire);
struct DL;

void Spire_RemoveLoHierarchy(SPIRE *pspire) {
    RemoveLoHierarchy(pspire);
    RemoveDlEntry(&g_sw.dlSpire, pspire);
}
}
