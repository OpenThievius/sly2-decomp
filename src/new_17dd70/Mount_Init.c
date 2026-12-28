/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mount.h"

void SoHit_Init(struct SOHIT *pso);
void ClearAnimEntryOids(void *pobject, s32 centry, struct ANIMENTRY *aentry);
extern struct MOUNT *g_2dfb80;

void Mount_Init(struct MOUNT *pmount) {
    SoHit_Init(pmount);
    ClearAnimEntryOids(pmount, 5, pmount->aentry);
    pmount->state = -1;
    g_2dfb80 = pmount;
    pmount->field_0x2A8 = -1;
}
