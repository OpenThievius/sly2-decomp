/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "spire.h"
extern SW B_003DD490;
extern "C" {
void AddLoHierarchy(SPIRE *pspire);
void AppendDlEntry(DL *, SPIRE *);

void Spire_AddLoHierarchy(SPIRE *pspire) {
    AddLoHierarchy(pspire);
    AppendDlEntry(&B_003DD490.dlSpire, pspire);
}
}
