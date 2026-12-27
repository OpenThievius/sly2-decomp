// SPDX-License-Identifier: GPL-3.0-or-later
#include "blip.h"
#define CLASS_ID_BLIPG 0x1C
extern "C" {
extern SW B_003DD490;
void *PdlFromSwCid(SW *world, int classId);
void RemoveSlEntry(void *list, void *entry);
void FreeSlotheapPv(SLOTHEAP *heap, void *slot);

/* Takes a particle system off its class's list and frees its slot. */
void DeleteParticleSystem(BLIPG *blipg) {
    SW *world = &B_003DD490;
    RemoveSlEntry(PdlFromSwCid(world, CLASS_ID_BLIPG), blipg);
    FreeSlotheapPv(&world->slotheapBlipg, blipg);
}
}
