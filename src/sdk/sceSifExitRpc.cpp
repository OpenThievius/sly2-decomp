/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
extern "C" {
void sceSifExitCmd();
extern s32 g_fSifRpcInitialized;
void sceSifExitRpc(void) {
    sceSifExitCmd();
    g_fSifRpcInitialized = 0;
}
}
