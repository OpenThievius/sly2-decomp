// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
#include "grfentry.h"

#define PART_FLAG_CLEARED 8

/* the beacon over an object of the level (so_wr_22a908.cpp draws it), as its loader sees it: the three models it draws */
struct SOWATCH : SO {
    /* 0x150 */ u8 unknown_0x150[0x1C];
    /* 0x16C */ LO *head;
    /* 0x170 */ LO *beam;
    /* 0x174 */ LO *base;
};

void PostSoLoad(SOWATCH *);

/* an object's flags are in its own word, or in a shared entry when bit 0 of that word is clear */
static inline void ClearObjectFlags(LO *object, unsigned mask)
{
    unsigned flags = object->grfSw;
    if (((flags ^ 1) & 1) != 0)
        object->pgrfentry->grf &= ~mask;
    else
        object->grfSw = flags & ~mask;
}

// After the load: clears a flag of each model, which the beacon draws itself.
void PostLoadBeacon(SOWATCH *beacon)
{
    PostSoLoad(beacon);
    if (beacon->head) ClearObjectFlags(beacon->head, PART_FLAG_CLEARED);
    if (beacon->beam) ClearObjectFlags(beacon->beam, PART_FLAG_CLEARED);
    if (beacon->base) ClearObjectFlags(beacon->base, PART_FLAG_CLEARED);
}
