#include "sw.h"
extern SW B_003DD490;
extern "C" {
/* SPDX-License-Identifier: GPL-3.0-or-later */
struct SLOTHEAP;

void *PvAllocSlotheapImpl(struct SLOTHEAP *);

void *PvAllocAct(int cb) {
    return PvAllocSlotheapImpl(&B_003DD490.slotheapAct);
}
}
