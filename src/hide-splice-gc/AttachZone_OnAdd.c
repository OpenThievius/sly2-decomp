/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

struct LO;

void AddLoGrfEntry(struct LO *plo);
void AppendDlEntry(DL *pdl, void *pv);

void AttachZone_OnAdd(struct ATTACHZONE *attach) {
    AddLoGrfEntry((struct LO *)attach);
    AppendDlEntry(&g_sw_dlAttachZone, attach);
}
