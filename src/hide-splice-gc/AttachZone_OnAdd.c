/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

struct LO;

void AddLoGrfEntry(struct LO *plo);
void AppendDlEntry(struct DL *pdl, void *pv);

void AttachZone_OnAdd(struct ATTACHZONE *attach) {
    AddLoGrfEntry((struct LO *)attach);
    AppendDlEntry(&B_003E1438, attach);
}
