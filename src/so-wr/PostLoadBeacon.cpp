// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
#include "beacon.h"
#include "grfentry.h"

#define PART_FLAG_CLEARED 8

/* BEACON under the name the symbols here carry */
struct SOWATCH : BEACON {};

extern "C" void PostSoLoad(SOWATCH *);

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
extern "C" void PostLoadBeacon(SOWATCH *beacon)
{
    PostSoLoad(beacon);
    if (beacon->head) ClearObjectFlags(beacon->head, PART_FLAG_CLEARED);
    if (beacon->beam) ClearObjectFlags(beacon->beam, PART_FLAG_CLEARED);
    if (beacon->base) ClearObjectFlags(beacon->base, PART_FLAG_CLEARED);
}
