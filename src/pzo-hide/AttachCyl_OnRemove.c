/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"
struct LO;

void RemoveAloHierarchy(struct LO *plo);
void RemoveDlEntry(DL *pdl, void *pv);

void AttachCyl_OnRemove(struct ATTACHCYL *attach) {
    RemoveAloHierarchy(attach);
    RemoveDlEntry(&g_sw_dlAttachCyl, attach);
}
