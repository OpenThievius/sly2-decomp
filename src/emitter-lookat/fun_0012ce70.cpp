/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "slotheaps.h"
#include "sw.h"
#include "types.h"
extern SW B_003DD490;
extern "C" {
void func_0012CE70(void **ppv) {
    FreeSlotheapPv(&B_003DD490.field_0x3DC4, ppv);
}
}
