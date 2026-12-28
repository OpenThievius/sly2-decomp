/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

void SoHit_Init(struct SOHIT *pso);
void ClearAnimEntryOids(struct GRAB *, s32, struct ANIMENTRY *);

void Grab_Init(struct GRAB *grab) {
    SoHit_Init(grab);
    ClearAnimEntryOids(grab, 3, grab->aentry);
}
