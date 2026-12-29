// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "types.h"

extern struct SLOTHEAP g_slotheapStreamAmb; /* the stream emitters' slot heap (0x3C0-byte slots; the sound system's heapStreamAmb) */

void FreeStreamAmb(void *pv) {
    FreeSlotheapPv(&g_slotheapStreamAmb, pv);
}
