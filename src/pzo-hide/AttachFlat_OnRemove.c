/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

struct LO;
void RemoveAloHierarchy(struct LO *plo);
void RemoveDlEntry(struct DL *pdl, void *pv);

void AttachFlat_OnRemove(struct ATTACHFLAT *attach) {
    RemoveAloHierarchy(attach);
    RemoveDlEntry(&g_sw_dlAttachFlat, attach);
}
