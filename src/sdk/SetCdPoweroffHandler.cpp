/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "interrupts.h"
extern "C" {
void func_0023ADA8(int, void (*)(void), int);
extern s32 g_fCdCallbackBlocked;
extern s32 D_002C6788;
void HandleCdPoweroff(void);
s32 SetCdPoweroffHandler(void) {
    g_fCdCallbackBlocked = 1;
    s32 interrupts = DIntr();
    func_0023ADA8(0x80000012, HandleCdPoweroff, 0);
    if (interrupts != 0) {
        EIntr();
    }
    g_fCdCallbackBlocked = 0;
    D_002C6788 = 1;
    return 1;
}
}
