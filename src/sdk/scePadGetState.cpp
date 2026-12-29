/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pad.h"
extern "C" {
PADFRAME *func_00243270(s32 port, s32 slot);
extern PADPORT g_apadport[];
u8 scePadGetState(s32 port, s32 slot) {
    if (g_apadport[port].slot[slot].opened == 0) {
        return 0;
    }
    return func_00243270(port, slot)->requestState;
}
}
