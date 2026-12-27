// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "types.h"

extern struct SLOTHEAP B_003DD05C; /* the emitters' slot heap (AMB, 0x70-byte slots; the sound system's heapAmb) */

void FreeAmb(void *pv) {
    FreeSlotheapPv(&B_003DD05C, pv);
}
