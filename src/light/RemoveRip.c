/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "rip.h"
struct RIP;

void ReleaseEffect(struct RIP *effect);
void RemoveDlEntry(DL *pdl, void *pv);

void RemoveRip(struct RIP *rip) {
    RemoveDlEntry(&rip->pripg->rips, rip);
    ReleaseEffect(rip);
}
