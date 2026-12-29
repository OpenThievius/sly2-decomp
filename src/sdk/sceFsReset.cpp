/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
extern "C" {
void *memset(void *destination, s32 value, u32 size);
extern s32 B_0044BDA8;
extern s32 g_fSceFsInitialized;
s32 sceFsReset(void) {
    g_fSceFsInitialized = 0;
    memset(&B_0044BDA8, 0, 4);
    return 0;
}
}
