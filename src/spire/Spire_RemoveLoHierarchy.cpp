/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "spire.h"
extern SW B_003DD490;
extern "C" {

void RemoveLoHierarchy(struct SPIRE *pspire);
void RemoveDlEntry(struct DL *, struct SPIRE *);

void Spire_RemoveLoHierarchy(struct SPIRE *pspire) {
    RemoveLoHierarchy(pspire);
    RemoveDlEntry(&B_003DD490.dlSpire, pspire);
}
}
