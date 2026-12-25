// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#define CLASS_ID_BLIPG 0x1C
#define BLIPG_SLOTHEAP_OFFSET 0x4070 /* sw.h's SW::slotheapBlipg */
extern "C" {
extern char B_003DD490[];
s32 PdlFromSwCid(char *world, s32 classId);
void RemoveSlEntry(s32 list, s32 entry);
void FreeSlotheapPv(char *heap, s32 slot);

/* Takes a particle system off its class's list and frees its slot. */
void DeleteParticleSystem(s32 blipg) {
    char *world = B_003DD490;
    RemoveSlEntry(PdlFromSwCid(world, CLASS_ID_BLIPG), blipg);
    FreeSlotheapPv(world + BLIPG_SLOTHEAP_OFFSET, blipg);
}

}
