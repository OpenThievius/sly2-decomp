/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"
struct ANIMENTRY;
struct SOHIT;

void SoHit_Init(struct SOHIT *pso);
void ClearAnimEntryOids(void *unused, int count, struct ANIMENTRY *pentry);

void Grab_Init(struct GRAB *grab) {
    SoHit_Init(grab);
    ClearAnimEntryOids(grab, 3, grab->aentry);
}
