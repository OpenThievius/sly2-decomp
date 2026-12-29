/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

struct LO;

void RemoveAloHierarchy(struct LO *plo);
void RemoveDlEntry(DL *pdl, void *pv);

void AttachPt_OnRemove(struct ATTACHPT *attach) {
    RemoveAloHierarchy((struct LO *)attach);
    RemoveDlEntry(&g_sw_dlAttachPt, attach);
}
