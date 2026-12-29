/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "spire.h"
struct LO;
extern SW g_sw;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
void RemoveLoHierarchy(LO *plo);
struct DL;

void Spire_RemoveLoHierarchy(SPIRE *pspire) {
    RemoveLoHierarchy((LO *)pspire);
    RemoveDlEntry(&g_sw.dlSpire, pspire);
}
}
