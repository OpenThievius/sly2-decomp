// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "types.h"
extern SW B_003DD490;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {

struct SLOTHEAP;

void func_0020CA20(void *pv) {
    FreeSlotheapPv(&B_003DD490.field_0x4660, pv);
}
}
