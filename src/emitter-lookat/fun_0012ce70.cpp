/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "types.h"
extern SW B_003DD490;
extern "C" {

struct SLOTHEAP;
void FreeSlotheapPv(struct SLOTHEAP *pslotheap, void **ppv);

void func_0012CE70(void **ppv) {
    FreeSlotheapPv(&B_003DD490.field_0x3DC4, ppv);
}
}
