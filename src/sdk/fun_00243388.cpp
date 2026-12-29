/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "pad.h"
#include "interrupts.h"
extern "C" {
PADFRAME *func_00243270(s32, s32);
extern PADPORT g_apadport[];
u8 func_00243388(s32 port, s32 slot) {
    if (g_apadport[port].slot[slot].opened == 0) {
        return 0x63;
    }
    s32 interrupts = DIntr();
    PADFRAME *frame = func_00243270(port, slot);
    if (frame->state == 6) {
        if (frame->requestState == 2) {
            if (interrupts == 1) {
                EIntr();
            }
            return 5;
        }
    }
    if (interrupts == 1) {
        EIntr();
    }
    return frame->state;
}
}
