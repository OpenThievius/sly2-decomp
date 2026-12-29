/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

void AddLoGrfEntry(struct LO *plo);
void AppendDlEntry(struct DL *pdl, void *pv);

void AttachCrv_OnAdd(struct ATTACHCRV *attach) {
    AddLoGrfEntry(attach);
    AppendDlEntry(&g_sw_dlAttachCrv, attach);
}
