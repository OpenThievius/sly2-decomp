/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

void AddLoGrfEntry(struct ATTACHZONE *);
void AppendDlEntry(struct DL *pdl, void *pv);

void AttachZone_OnAdd(struct ATTACHZONE *attach) {
    AddLoGrfEntry(attach);
    AppendDlEntry(&B_003E1438, attach);
}
