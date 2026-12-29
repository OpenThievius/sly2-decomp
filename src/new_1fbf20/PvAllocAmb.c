// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "slotheaps.h"

struct SLOTHEAP;
extern struct SLOTHEAP g_slotheapAmb; /* the emitters' slot heap (AMB, 0x70-byte slots; the sound system's heapAmb) */

void *PvAllocAmb(u32 cb) { /* the class's operator new: cb (the object size) is not used */
    return PvAllocSlotheapImpl(&g_slotheapAmb);
}
