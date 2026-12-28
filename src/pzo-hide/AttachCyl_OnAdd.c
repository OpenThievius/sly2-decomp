/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

void AddLoGrfEntry(struct LO *plo);
void AppendDlEntry(struct DL *pdl, void *pv);

void AttachCyl_OnAdd(struct ATTACHCYL *attach) {
    AddLoGrfEntry(attach);
    AppendDlEntry(&g_sw_dlAttachCyl, attach);
}
