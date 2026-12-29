/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"
struct SOHIT;

void SoHit_PostLoad(struct SOHIT *psohit);
void ResolveAnimEntryOids(struct LO *ploContext, s32 centry, struct ANIMENTRY *aentry);

void Grab_PostLoad(struct GRAB *grab) {
    SoHit_PostLoad(grab);
    ResolveAnimEntryOids(grab, 3, grab->aentry);
}
