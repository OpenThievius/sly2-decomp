/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "spire.h"
struct LO;
extern SW g_sw;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
void AddLoHierarchy(LO *plo);
struct DL;

void Spire_AddLoHierarchy(SPIRE *pspire) {
    AddLoHierarchy((LO *)pspire);
    AppendDlEntry(&g_sw.dlSpire, pspire);
}
}
