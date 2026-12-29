/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
extern "C" {
void *memset(void *destination, s32 value, u32 size);
extern s32 B_0044C268;
extern s32 g_fLoadFileBound;
s32 sceSifLoadFileReset(void) {
    g_fLoadFileBound = -1;
    memset(&B_0044C268, 0, 4);
    return 0;
}
}
