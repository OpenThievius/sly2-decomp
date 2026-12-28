/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "dl.h"
extern SW B_003DD490;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {

void func_001F3E00();

void func_001BAD80(void *pentry) {
    func_001F3E00();
    RemoveDlEntry(&B_003DD490.field_0x3FC0, pentry);
}
}
