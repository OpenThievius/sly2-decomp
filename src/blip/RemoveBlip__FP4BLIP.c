/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "blipview.h"

void AppendDlEntry(struct DL *pdl, void *pv);
void RemoveDlEntry(struct DL *pdl, void *pv);
extern struct DL g_dlBlipRelease; /* the particle chunks to free at the end of the frame */

/* Takes a chunk from its particle system and queues it to be freed. */
void RemoveBlip__FP4BLIP(struct BLIPVIEW *blip) {
    RemoveDlEntry(&blip->pblipg->dlBlips, blip);
    AppendDlEntry(&g_dlBlipRelease, blip);
}
