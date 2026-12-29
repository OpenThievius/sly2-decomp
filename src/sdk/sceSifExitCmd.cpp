/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
extern "C" {
int RemoveDmacHandler(int, int);
int DisableDmac(int);
extern s32 B_0044EDD4;
extern s32 g_fSifCmdInitialized;
void sceSifExitCmd(void) {
    DisableDmac(5);
    RemoveDmacHandler(5, B_0044EDD4);
    g_fSifCmdInitialized = 0;
}
}
