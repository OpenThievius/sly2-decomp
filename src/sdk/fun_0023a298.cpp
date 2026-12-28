/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "interrupts.h"
extern "C" {
s32 func_0023A228();
s32 func_0023A298(void) {
    s32 interrupts = DIntr();
    s32 result = func_0023A228();
    if (interrupts != 0) {
        EIntr();
    }
    return result;
}
}
