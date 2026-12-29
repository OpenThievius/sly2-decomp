// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "slotheaps.h"

struct SLOTHEAP;
extern struct SLOTHEAP g_slotheapStreamAmb; /* the stream emitters' slot heap (0x3C0-byte slots; the sound system's heapStreamAmb) */

void *PvAllocStreamAmb(u32 cb) { /* the class's operator new: cb (the object size) is not used */
    return PvAllocSlotheapImpl(&g_slotheapStreamAmb);
}
