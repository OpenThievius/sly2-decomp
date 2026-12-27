/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

void RemoveAloHierarchy(void *);
void RemoveDlEntry(struct DL *pdl, void *pv);

void AttachFlat_OnRemove(struct ATTACHFLAT *attach) {
    RemoveAloHierarchy(attach);
    RemoveDlEntry(&B_003E1408, attach);
}
