/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

struct LO;

struct LO;
void AddLoGrfEntry(struct LO *plo);
void AppendDlEntry(struct DL *pdl, void *pv);

void AttachPt_OnAdd(struct ATTACHPT *attach) {
    AddLoGrfEntry((struct LO *)attach);
    AppendDlEntry(&g_sw_dlAttachPt, attach);
}
