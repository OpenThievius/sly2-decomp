// SPDX-License-Identifier: GPL-3.0-or-later
#include "blip.h"
#define CLASS_ID_BLIPG 0x1C
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
extern SW B_003DD490;
struct SL;
struct SW;
SL *PdlFromSwCid(SW *psw, s32 cid);
struct SL;
void RemoveSlEntry(SL *list, void *entry);

/* Takes a particle system off its class's list and frees its slot. */
void DeleteParticleSystem(BLIPG *blipg) {
    SW *world = &B_003DD490;
    RemoveSlEntry(PdlFromSwCid(world, CLASS_ID_BLIPG), blipg);
    FreeSlotheapPv(&world->slotheapBlipg, blipg);
}
}
