/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mpeg.h"
extern "C" {
void sceIpuRestartDMA(IPUSTATE *state);
s32 func_0024B9C8(MPEGHANDLE *handle) {
    sceIpuRestartDMA(&handle->state->ipuState);
    return 1;
}
}
