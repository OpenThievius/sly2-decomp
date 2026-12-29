/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
extern void (*B_004502C8)(s32);
extern u32 B_004502CC;
extern s32 B_004502D0;
extern s32 g_fCdCallbackBlocked;
void HandleCdPoweroff(void)
{
    u32 savedGlobalPointer;
    if (B_004502C8 != 0 && g_fCdCallbackBlocked == 0) {
        savedGlobalPointer = SwapGlobalPointer(&B_004502CC);
        B_004502C8(B_004502D0);
        WriteGlobalPointer(savedGlobalPointer);
    }
}
