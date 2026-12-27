/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
extern SW B_003DD490;
extern "C" {
struct SLOTHEAP;

char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);

void *PvAllocAct(int cb) {
    return PvAllocSlotheapImpl(&B_003DD490.slotheapAct);
}
}
