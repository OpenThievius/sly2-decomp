/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "interrupts.h"
extern "C" {
s32 func_0023A2F0(u32);
s32 func_0023A3A0(u32 handle) {
    s32 interrupts = DIntr();
    s32 result = func_0023A2F0(handle);
    if (interrupts != 0) {
        EIntr();
    }
    return result;
}
}
