/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mount.h"

struct ANIMENTRY;
struct SOHIT;
void SoHit_Init(struct SOHIT *pso);
void ClearAnimEntryOids(void *unused, int count, struct ANIMENTRY *pentry);
extern struct MOUNT *g_2dfb80;

void Mount_Init(struct MOUNT *pmount) {
    SoHit_Init(pmount);
    ClearAnimEntryOids(pmount, 5, pmount->aentry);
    pmount->state = -1;
    g_2dfb80 = pmount;
    pmount->field_0x2A8 = -1;
}
