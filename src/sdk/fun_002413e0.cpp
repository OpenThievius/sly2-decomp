// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
/* An EE address as the DMA controller takes it: scratchpad (0x7xxxxxxx) becomes its 0x8xxxxxxx alias. */
uptr func_002413E0(void *pvAddress) {
    uptr address = (uptr)pvAddress;
    if ((address >> 28) == 7) {
        address &= 0x0FFFFFFF;
        address |= 0x80000000;
    }
    return address;
}
}
