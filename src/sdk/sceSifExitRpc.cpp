/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
extern "C" {
void sceSifExitCmd();
extern s32 D_002C49F0;
void sceSifExitRpc(void) {
    sceSifExitCmd();
    D_002C49F0 = 0;
}
}
