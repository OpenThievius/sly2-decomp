// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "types.h"

extern struct SLOTHEAP g_slotheapAmb; /* the emitters' slot heap (AMB, 0x70-byte slots; the sound system's heapAmb) */

void FreeAmb(void *pv) {
    FreeSlotheapPv(&g_slotheapAmb, pv);
}
