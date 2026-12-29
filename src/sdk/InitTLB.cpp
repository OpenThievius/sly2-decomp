/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
extern "C" {
s32 GetMemorySize();
void _InitTLB();
int InitTLB32MB();
void InitTLB(void) {
    if (GetMemorySize() == 0x02000000) {
        InitTLB32MB();
        return;
    }
    _InitTLB();
}
}
