/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

struct LO;

void RemoveAloHierarchy(struct LO *plo);
void RemoveDlEntry(struct DL *pdl, void *pv);

void AttachZone_OnRemove(struct ATTACHZONE *attach) {
    RemoveAloHierarchy((struct LO *)attach);
    RemoveDlEntry(&g_sw_dlAttachZone, attach);
}
