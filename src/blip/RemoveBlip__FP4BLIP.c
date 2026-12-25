/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "blipview.h"

void AppendDlEntry(struct DL *list, void *entry);
void RemoveDlEntry(struct DL *list, void *entry);
extern struct DL B_002DEB00; /* the particle chunks to free at the end of the frame */

/* Takes a chunk from its particle system and queues it to be freed. */
void RemoveBlip__FP4BLIP(struct BLIPVIEW *blip) {
    RemoveDlEntry(&blip->pblipg->dlBlips, blip);
    AppendDlEntry(&B_002DEB00, blip);
}
